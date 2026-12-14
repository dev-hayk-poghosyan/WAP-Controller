# WAP Onboard Systems (Virtual Desk)

Virtual cab desk for the WAP locomotive. The `wap_controller` app talks to the train
simulator over UDP using packed binary structs defined in:

`src/neokon-shared/TrainControls/Wap/WapVarsToVirtualControlViewer.h`

All structs use `#pragma pack(push, 1)`. Layout is little-endian. Booleans are 1 byte
(`0` / `1`).

**Source of truth:** that header (+ `static_assert` sizes). Update this README when the
header changes.

---

## Network (`data/wap.xml`)

```xml
<TrainSim ip="127.0.0.1" bind_port="2000" send_port="1999"/>
```

| Direction | Struct | Size | Desk port | Meaning |
|-----------|--------|------|-----------|---------|
| Sim → desk | `DataToDesk` | **52** | desk **listens** `bind_port` (2000) | lamps + gauges |
| Desk → sim | `Controls` | **35** | desk **sends** to `send_port` (1999) | switches / levers |

Packets shorter than the expected size are ignored by the desk.

Other config knobs: `Geometry` (window position), `Debug` (periodic control push),
`TopMost` (always-on-top). Sound uses system default via `QSound`.

---

## Protocol: Sim → Desk (`DataToDesk`, 52 bytes)

Python format: `<12B10f`

### Indicator lamps (bytes 0–6)

| Offset | Field | UI |
|--------|-------|-----|
| 0 | `lsdj` | LSDJ |
| 1 | `lsaf` | LSAF |
| 2 | `lsho` | LSHO |
| 3 | `lsp` | LSP |
| 4 | `lsce` | LSCE |
| 5 | `lsvw` | LSVW |
| 6 | `lsfi` | LSFI |

### Button / switch illumination (bytes 7–11)

Driven by the sim; independent of switch position.

| Offset | Field | UI |
|--------|-------|-----|
| 7 | `bpcsLamp` | BPCS lamp |
| 8 | `bppbLamp` | BPPB lamp |
| 9 | `bpvrLamp` | BPVR lamp |
| 10 | `bpfaLamp` | BPFA lamp |
| 11 | `bpflLamp` | BPFL lamp |

### Gauges (bytes 12–51, little-endian `float`)

| Offset | Field | UI |
|--------|-------|-----|
| 12 | `bcLeft` | GaugeBCLeft |
| 16 | `bcRight` | GaugeBCRight |
| 20 | `mr` | GaugeMR |
| 24 | `fr` | GaugeFR |
| 28 | `u` | GaugeU |
| 32 | `bogie1` | GaugeBogie1 |
| 36 | `bogie2` | GaugeBogie2 |
| 40 | `af` | GaugeAF / GaugeAFRed |
| 44 | `bp` | GaugeBP |
| 48 | `uba` | GaugeUBA |

---

## Protocol: Desk → Sim (`Controls`, 35 bytes)

Python format: `<9B3BBffB8B5B`

### Push / key bools (bytes 0–8)

| Offset | Field | UI |
|--------|-------|-----|
| 0 | `sanding` | Sanding |
| 1 | `pvef` | PVEF |
| 2 | `vigilance` | Vigilance |
| 3 | `emergencyStop` | EmergencyStop |
| 4 | `bpcs` | BPCS |
| 5 | `bppb` | BPPB |
| 6 | `bpvr` | BPVR |
| 7 | `bpfa` | BPFA |
| 8 | `bpfl` | BPFL (switch position; lamp is `bpflLamp` the other way) |

### Multi-position enums (bytes 9–11)

| Offset | Field | Values |
|--------|-------|--------|
| 9 | `horn` | 0 Off, 1 Up, 2 Down |
| 10 | `blKey` | 0 Off, 1 C, 2 D |
| 11 | `reversor` | 0 Neutral, 1 Forward, 2 Reverse |

### Levers (bytes 12–21)

| Offset | Field | Type | Notes |
|--------|-------|------|--------|
| 12 | `autoBrake` | `uint8` enum | 0 Release … 5 Neutral (see below) |
| 13 | `autoBrakeService` | `float` | 0..1 only between InitApp–FullService; else 0 |
| 17 | `directBrake` | `float` | 0..1 |
| 21 | `controller` | `uint8` enum | 0 BeMax … 6 TeMax (3 = Zero) |

`AutoBrakePosition`: 0 Release, 1 Run, 2 InitApp, 3 FullService, 4 Emergency, 5 Neutral.

> **Note:** auto brake is currently split across enum + float.

### 2-position switches (bytes 22–29)

| Offset | Field | UI | Notes |
|--------|-------|-----|--------|
| 22 | `zban` | ZBAN | |
| 23 | `zlc` | ZLC | |
| 24 | `zli` | ZLI | |
| 25 | `zldd` | ZLDD | |
| 26 | `zlpw` | ZLPW | |
| 27 | `zlfr` | ZLFR | |
| 28 | `ztel` | ZTEL | |
| 29 | `zprd` | ZPRD | false = Full, true = Dim |

### 3-position switches (bytes 30–34)

| Offset | Field | Values |
|--------|-------|--------|
| 30 | `blpr` | 0 F, 1 Off, 2 R |
| 31 | `zpt` | 0 Dn, 1 O, 2 Up (spring-return to O) |
| 32 | `bldj` | 0 Off, 1 O, 2 On (spring-return to O) |
| 33 | `blcp` | 0 Off, 1 Auto, 2 Main (**latching**) |
| 34 | `blho` | 0 Off, 1 O, 2 On (spring-return to O) |

---

## Local test tools

| Script | Role |
|--------|------|
| `scripts/test_to_wap_controller.py` | Send `DataToDesk` (52 B) → desk `:2000` |
| `scripts/test_from_wap_controller.py` | Receive `Controls` (35 B) on `:1999` |

```bash
python scripts/test_to_wap_controller.py
python scripts/test_from_wap_controller.py
```

---

## Build (quick start)

Needs: CMake, Git, Visual Studio 2022 (x64). C++20 (for SMC logger / `std::format`).

1. Clone the repo; run `git-advanced-ignore-on.sh` if used by the team.
2. CMake: source `3rdparty/build`, create a deps build dir → Configure (VS x64) → Generate → build deps.
3. CMake: source repo root, create app build dir → set `DEPS_BUILD_DIR` to the deps build → Configure → Generate.
4. Build target **`wap_controller`**.
5. Run with `data/wap.xml` beside the executable (copied by build / as per project layout).

Editor: spaces (see `.editorconfig`), ~100-column guideline preferred.

---

## Main code map

| Path | Role |
|------|------|
| `src/wap/WapController.*` | UI wiring, UDP send/recv |
| `src/wap/WapConfiguration.*` | XML settings |
| `src/wap/ControllerMain.cpp` | App entry |
| `src/neokon-shared/TrainControls/Wap/WapVarsToVirtualControlViewer.h` | Packet layout |
| `ui/wapController.ui` | Desk layout |
| `data/wap.xml` | Runtime config |
