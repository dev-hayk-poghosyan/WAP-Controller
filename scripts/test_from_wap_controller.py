#!/usr/bin/env python3
"""
Visual receiver for WAP desk Controls (UDP from virtual desk → train sim).

Matches Wap::Controls in WapVarsToVirtualControlViewer.h (pack(1)):
  9 x bool + 3 x uint8 enums + uint8 autoBrake + float autoBrakeService
  + float directBrake + uint8 controller + 8 x bool 2-pos + 5 x uint8 3-pos = 35 bytes

  autoBrake        = AutoBrakePosition enum (InitApp held while in service band)
  autoBrakeService = float 0..1 between InitApp and FullService (0 elsewhere)
  directBrake      = float 0..1, sent continuously while dragging
  controller       = ControllerPosition enum (BeMax=0 .. TeMax=6, Zero=3 default)

Desk sends to TrainSim send_port from data/wap.xml (default 1999).

  python tools/test_wap_controls_rx.py
"""

from __future__ import annotations

import socket
import struct
import tkinter as tk
from tkinter import ttk

BOOL_NAMES = (
    "sanding",
    "pvef",
    "vigilance",
    "emergencyStop",
    "bpcs",
    "bppb",
    "bpvr",
    "bpfa",
    "bpfl",
)

HORN = {0: "Off", 1: "Up", 2: "Down"}
BL_KEY = {0: "Off", 1: "C", 2: "D"}
REVERSOR = {0: "Neutral", 1: "Forward", 2: "Reverse"}
AUTO_BRAKE = {
    0: "Release",
    1: "Run",
    2: "InitApp",
    3: "FullService",
    4: "Emergency",
    5: "Neutral",
}
CONTROLLER = {
    0: "BeMax",
    1: "DownTwoThird",
    2: "DownOneThird",
    3: "Zero",
    4: "UpOneThird",
    5: "UpTwoThird",
    6: "TeMax",
}
BLPR = {0: "F", 1: "Off", 2: "R"}
ZPT = {0: "Dn", 1: "O", 2: "Up"}
BLDJ = {0: "Off", 1: "O", 2: "On"}
BLCP = {0: "Off", 1: "Auto", 2: "Main"}
BLHO = {0: "Off", 1: "O", 2: "On"}
SWITCH3_ENUMS = {
    "blpr": BLPR,
    "zpt": ZPT,
    "bldj": BLDJ,
    "blcp": BLCP,
    "blho": BLHO,
}

LEVER_LABELS = (
    ("autoBrake", "autoBrake (notch enum)"),
    ("autoBrakeService", "autoBrakeService (0..1)"),
    ("directBrake", "directBrake (0..1)"),
    ("controller", "controller (notch enum)"),
)
SWITCH2_NAMES = ("zban", "zlc", "zli", "zldd", "zlpw", "zlfr", "ztel", "zprd")
SWITCH3_NAMES = ("blpr", "zpt", "bldj", "blcp", "blho")

# 9B bools + 3B enums + B autoBrake + f autoBrakeService + f directBrake + B controller + 8B 2-pos + 5B 3-pos
PACKET_FMT = "<9B3BBffB8B5B"
PACKET_SIZE = struct.calcsize(PACKET_FMT)  # 35

DEFAULT_HOST = "0.0.0.0"
DEFAULT_PORT = 1999  # data/wap.xml TrainSim send_port


def enum_label(mapping: dict[int, str], value: int) -> str:
    return f"{value} ({mapping.get(value, '?')})"


def format_lever(name: str, value: float | int) -> str:
    if name == "autoBrake":
        return enum_label(AUTO_BRAKE, int(value))
    if name == "controller":
        return enum_label(CONTROLLER, int(value))
    return f"{float(value):.3f}"


class ControlsReceiverApp(tk.Tk):
    def __init__(self) -> None:
        super().__init__()
        self.title("WAP controls receiver")
        self.minsize(560, 640)

        self._host = tk.StringVar(value=DEFAULT_HOST)
        self._port = tk.IntVar(value=DEFAULT_PORT)
        self._status = tk.StringVar(value=f"idle — expect {PACKET_SIZE} B on :{DEFAULT_PORT}")
        self._packets = tk.IntVar(value=0)
        self._sock: socket.socket | None = None

        self._bool_vars: dict[str, tk.StringVar] = {}
        self._enum_vars: dict[str, tk.StringVar] = {
            "horn": tk.StringVar(value="—"),
            "blKey": tk.StringVar(value="—"),
            "reversor": tk.StringVar(value="—"),
        }
        self._lever_vars: dict[str, tk.StringVar] = {
            name: tk.StringVar(value="—") for name, _ in LEVER_LABELS
        }
        self._switch_vars: dict[str, tk.StringVar] = {
            n: tk.StringVar(value="—") for n in (*SWITCH2_NAMES, *SWITCH3_NAMES)
        }

        self._build_ui()
        self._start_listen()
        self.after(50, self._poll)

    def _build_ui(self) -> None:
        top = ttk.Frame(self, padding=8)
        top.pack(fill=tk.X)

        ttk.Label(top, text="Bind").grid(row=0, column=0, sticky=tk.W)
        ttk.Entry(top, textvariable=self._host, width=14).grid(row=0, column=1, padx=4)
        ttk.Label(top, text="Port").grid(row=0, column=2, sticky=tk.W, padx=(8, 0))
        ttk.Entry(top, textvariable=self._port, width=8).grid(row=0, column=3, padx=4)
        ttk.Button(top, text="Rebind", command=self._start_listen).grid(row=0, column=4, padx=8)
        ttk.Label(top, textvariable=self._packets).grid(row=0, column=5, sticky=tk.E)
        ttk.Label(top, text="pkts").grid(row=0, column=6, sticky=tk.W)

        body = ttk.Frame(self, padding=8)
        body.pack(fill=tk.BOTH, expand=True)

        left = ttk.Frame(body)
        left.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)

        bools = ttk.LabelFrame(left, text="Bools / buttons", padding=8)
        bools.pack(fill=tk.X, pady=(0, 8))
        for i, name in enumerate(BOOL_NAMES):
            var = tk.StringVar(value="off")
            self._bool_vars[name] = var
            ttk.Label(bools, text=name, width=14).grid(row=i // 2, column=(i % 2) * 2, sticky=tk.W)
            ttk.Label(bools, textvariable=var, width=6).grid(
                row=i // 2, column=(i % 2) * 2 + 1, sticky=tk.W, padx=(0, 12)
            )

        enums = ttk.LabelFrame(left, text="Multi-position", padding=8)
        enums.pack(fill=tk.X, pady=(0, 8))
        for row, name in enumerate(("horn", "blKey", "reversor")):
            ttk.Label(enums, text=name, width=14).grid(row=row, column=0, sticky=tk.W)
            ttk.Label(enums, textvariable=self._enum_vars[name]).grid(
                row=row, column=1, sticky=tk.W
            )

        levers = ttk.LabelFrame(left, text="Levers", padding=8)
        levers.pack(fill=tk.X, pady=(0, 8))
        for row, (name, label) in enumerate(LEVER_LABELS):
            ttk.Label(levers, text=label, width=24).grid(row=row, column=0, sticky=tk.W)
            ttk.Label(levers, textvariable=self._lever_vars[name], font=("Consolas", 9)).grid(
                row=row, column=1, sticky=tk.W
            )

        right = ttk.Frame(body)
        right.pack(side=tk.RIGHT, fill=tk.BOTH, padx=(8, 0))

        sw2 = ttk.LabelFrame(right, text="2-pos switches", padding=8)
        sw2.pack(fill=tk.X, pady=(0, 8))
        for row, name in enumerate(SWITCH2_NAMES):
            ttk.Label(sw2, text=name, width=8).grid(row=row, column=0, sticky=tk.W)
            ttk.Label(sw2, textvariable=self._switch_vars[name], width=4).grid(
                row=row, column=1, sticky=tk.W
            )

        sw3 = ttk.LabelFrame(right, text="3-pos switches", padding=8)
        sw3.pack(fill=tk.BOTH, expand=True)
        for row, name in enumerate(SWITCH3_NAMES):
            ttk.Label(sw3, text=name, width=8).grid(row=row, column=0, sticky=tk.W)
            ttk.Label(sw3, textvariable=self._switch_vars[name], width=16).grid(
                row=row, column=1, sticky=tk.W
            )

        ttk.Label(self, textvariable=self._status, padding=8).pack(fill=tk.X, side=tk.BOTTOM)

    def _start_listen(self) -> None:
        if self._sock is not None:
            try:
                self._sock.close()
            except OSError:
                pass
            self._sock = None

        host = self._host.get().strip() or DEFAULT_HOST
        try:
            port = int(self._port.get())
        except (tk.TclError, ValueError):
            self._status.set("invalid port")
            return

        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        try:
            sock.bind((host, port))
        except OSError as exc:
            sock.close()
            self._status.set(f"bind failed: {exc}")
            return

        sock.setblocking(False)
        self._sock = sock
        self._status.set(f"listening {host}:{port} — {PACKET_SIZE} B Controls")

    def _poll(self) -> None:
        if self._sock is not None:
            while True:
                try:
                    data, addr = self._sock.recvfrom(2048)
                except BlockingIOError:
                    break
                except OSError as exc:
                    self._status.set(f"recv error: {exc}")
                    break
                self._on_packet(data, addr)

        self.after(50, self._poll)

    def _on_packet(self, data: bytes, addr: tuple[str, int]) -> None:
        self._packets.set(self._packets.get() + 1)

        if len(data) < PACKET_SIZE:
            self._status.set(f"short packet {len(data)} B from {addr[0]}:{addr[1]} (need {PACKET_SIZE})")
            return

        values = struct.unpack(PACKET_FMT, data[:PACKET_SIZE])
        idx = 0

        for name in BOOL_NAMES:
            self._bool_vars[name].set("ON" if values[idx] else "off")
            idx += 1

        horn, bl_key, reversor = values[idx : idx + 3]
        idx += 3
        self._enum_vars["horn"].set(enum_label(HORN, horn))
        self._enum_vars["blKey"].set(enum_label(BL_KEY, bl_key))
        self._enum_vars["reversor"].set(enum_label(REVERSOR, reversor))

        for name, _ in LEVER_LABELS:
            self._lever_vars[name].set(format_lever(name, values[idx]))
            idx += 1

        for name in SWITCH2_NAMES:
            self._switch_vars[name].set("ON" if values[idx] else "off")
            idx += 1

        for name in SWITCH3_NAMES:
            self._switch_vars[name].set(enum_label(SWITCH3_ENUMS[name], int(values[idx])))
            idx += 1

        extra = f" (+{len(data) - PACKET_SIZE} B)" if len(data) > PACKET_SIZE else ""
        self._status.set(f"ok from {addr[0]}:{addr[1]} — {PACKET_SIZE} B{extra}")


def main() -> None:
    app = ControlsReceiverApp()
    app.mainloop()


if __name__ == "__main__":
    main()
