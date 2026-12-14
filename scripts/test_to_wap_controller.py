#!/usr/bin/env python3
"""
Visual tester for WAP desk gauges / lamps (UDP DataToDesk).

12 bools + 10 floats = 52 bytes. Requires only Python stdlib (tkinter).

  python scripts/test_to_wap_controller.py
"""

from __future__ import annotations

import socket
import struct
import tkinter as tk
from tkinter import ttk

GAUGE_NAMES = (
    "bcLeft",
    "bcRight",
    "mr",
    "fr",
    "u",
    "bogie1",
    "bogie2",
    "af",
    "bp",
    "uba",
)
LAMP_NAMES = (
    "lsdj", "lsaf", "lsho", "lsp", "lsce", "lsvw", "lsfi",
    "bpcsLamp", "bppbLamp", "bpvrLamp", "bpfaLamp", "bpflLamp",
)

# Slider ranges aligned with WapController.ui Min/Max
GAUGE_RANGES: dict[str, tuple[float, float]] = {
    "bcLeft": (0.0, 7.0),
    "bcRight": (0.0, 7.0),
    "mr": (0.0, 11.0),
    "fr": (0.0, 11.0),
    "u": (0.0, 30.0),
    "bogie1": (-100.0, 100.0),
    "bogie2": (-100.0, 100.0),
    "af": (0.0, 11.0),
    "bp": (0.0, 7.0),
    "uba": (0.0, 150.0),
}

PACKET_FMT = f"<{len(LAMP_NAMES)}B{len(GAUGE_NAMES)}f"
PACKET_SIZE = struct.calcsize(PACKET_FMT)

DEFAULT_HOST = "127.0.0.1"
DEFAULT_PORT = 2000


def pack_packet(lamps: list[int], gauges: list[float]) -> bytes:
    return struct.pack(PACKET_FMT, *lamps, *gauges)


class GaugeTesterApp(tk.Tk):
    def __init__(self) -> None:
        super().__init__()
        self.title("WAP gauge tester")
        self.minsize(420, 640)

        self._sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._gauge_vars: dict[str, tk.DoubleVar] = {}
        self._gauge_entries: dict[str, ttk.Entry] = {}
        self._lamp_vars: dict[str, tk.BooleanVar] = {}
        self._updating = False

        self._host = tk.StringVar(value=DEFAULT_HOST)
        self._port = tk.IntVar(value=DEFAULT_PORT)
        self._auto_send = tk.BooleanVar(value=True)
        self._status = tk.StringVar(value=f"packet {PACKET_SIZE} bytes → {DEFAULT_HOST}:{DEFAULT_PORT}")

        self._build_ui()

    def _build_ui(self) -> None:
        top = ttk.Frame(self, padding=8)
        top.pack(fill=tk.X)

        ttk.Label(top, text="Host").grid(row=0, column=0, sticky=tk.W)
        ttk.Entry(top, textvariable=self._host, width=16).grid(row=0, column=1, padx=4)
        ttk.Label(top, text="Port").grid(row=0, column=2, sticky=tk.W, padx=(8, 0))
        ttk.Entry(top, textvariable=self._port, width=8).grid(row=0, column=3, padx=4)
        ttk.Checkbutton(top, text="Auto-send", variable=self._auto_send).grid(
            row=0, column=4, padx=8
        )

        btns = ttk.Frame(self, padding=(8, 0))
        btns.pack(fill=tk.X)
        ttk.Button(btns, text="Send", command=self.send_now).pack(side=tk.LEFT, padx=2)
        ttk.Button(btns, text="Zero all", command=self.zero_all).pack(side=tk.LEFT, padx=2)
        ttk.Button(btns, text="Lamps on", command=lambda: self.set_all_lamps(True)).pack(
            side=tk.LEFT, padx=2
        )
        ttk.Button(btns, text="Lamps off", command=lambda: self.set_all_lamps(False)).pack(
            side=tk.LEFT, padx=2
        )

        body = ttk.Frame(self, padding=8)
        body.pack(fill=tk.BOTH, expand=True)

        gauges_frame = ttk.LabelFrame(body, text="Gauges", padding=8)
        gauges_frame.pack(fill=tk.BOTH, expand=True, side=tk.LEFT)

        for row, name in enumerate(GAUGE_NAMES):
            lo, hi = GAUGE_RANGES[name]
            var = tk.DoubleVar(value=0.0)
            self._gauge_vars[name] = var

            ttk.Label(gauges_frame, text=name, width=10).grid(row=row, column=0, sticky=tk.W, pady=2)

            scale = ttk.Scale(
                gauges_frame,
                from_=lo,
                to=hi,
                variable=var,
                orient=tk.HORIZONTAL,
                length=220,
                command=lambda _v, n=name: self._on_slider(n),
            )
            scale.grid(row=row, column=1, sticky=tk.EW, padx=4)

            entry = ttk.Entry(gauges_frame, width=8)
            entry.insert(0, "0")
            entry.grid(row=row, column=2, padx=4)
            entry.bind("<Return>", lambda _e, n=name: self._on_entry(n))
            entry.bind("<FocusOut>", lambda _e, n=name: self._on_entry(n))
            self._gauge_entries[name] = entry

            ttk.Label(gauges_frame, text=f"{lo:g}…{hi:g}", width=10).grid(
                row=row, column=3, sticky=tk.W
            )

        gauges_frame.columnconfigure(1, weight=1)

        lamps_frame = ttk.LabelFrame(body, text="Lamps", padding=8)
        lamps_frame.pack(fill=tk.Y, side=tk.RIGHT, padx=(8, 0))

        for name in LAMP_NAMES:
            var = tk.BooleanVar(value=False)
            self._lamp_vars[name] = var
            ttk.Checkbutton(
                lamps_frame,
                text=name,
                variable=var,
                command=self._maybe_autosend,
            ).pack(anchor=tk.W, pady=2)

        status = ttk.Label(self, textvariable=self._status, padding=8)
        status.pack(fill=tk.X, side=tk.BOTTOM)

    def _on_slider(self, name: str) -> None:
        if self._updating:
            return
        value = self._gauge_vars[name].get()
        self._updating = True
        entry = self._gauge_entries[name]
        entry.delete(0, tk.END)
        entry.insert(0, f"{value:.2f}")
        self._updating = False
        self._maybe_autosend()

    def _on_entry(self, name: str) -> None:
        if self._updating:
            return
        text = self._gauge_entries[name].get().strip()
        try:
            value = float(text)
        except ValueError:
            self._status.set(f"invalid number for {name}: {text!r}")
            return

        lo, hi = GAUGE_RANGES[name]
        value = max(lo, min(hi, value))

        self._updating = True
        self._gauge_vars[name].set(value)
        entry = self._gauge_entries[name]
        entry.delete(0, tk.END)
        entry.insert(0, f"{value:.2f}")
        self._updating = False
        self._maybe_autosend()

    def _collect(self) -> tuple[list[int], list[float]]:
        lamps = [1 if self._lamp_vars[n].get() else 0 for n in LAMP_NAMES]
        gauges = [float(self._gauge_vars[n].get()) for n in GAUGE_NAMES]
        return lamps, gauges

    def _maybe_autosend(self) -> None:
        if self._auto_send.get():
            self.send_now()

    def send_now(self) -> None:
        host = self._host.get().strip() or DEFAULT_HOST
        try:
            port = int(self._port.get())
        except (tk.TclError, ValueError):
            self._status.set("invalid port")
            return

        lamps, gauges = self._collect()
        payload = pack_packet(lamps, gauges)
        try:
            self._sock.sendto(payload, (host, port))
        except OSError as exc:
            self._status.set(f"send failed: {exc}")
            return

        self._status.set(f"sent {PACKET_SIZE} B → {host}:{port}")

    def zero_all(self) -> None:
        self._updating = True
        for name in GAUGE_NAMES:
            self._gauge_vars[name].set(0.0)
            entry = self._gauge_entries[name]
            entry.delete(0, tk.END)
            entry.insert(0, "0")
        for name in LAMP_NAMES:
            self._lamp_vars[name].set(False)
        self._updating = False
        self.send_now()

    def set_all_lamps(self, on: bool) -> None:
        for name in LAMP_NAMES:
            self._lamp_vars[name].set(on)
        self._maybe_autosend()


def main() -> None:
    app = GaugeTesterApp()
    app.mainloop()


if __name__ == "__main__":
    main()
