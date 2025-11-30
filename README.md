# Mouse Tracker

### Real-time mouse position visualizer

## How it works?

- Opens raw mouse device (`/dev/input/mouse1`)
- Reads HID packets (movement packets have 0x08 flag)
- Draws circle at current mouse position
- Uses direct device reading bypassing X11/Wayland

## Requirements

- Linux only
- Root access (sudo) required
- Raylib library
- GCC (for compile)

## Usage

```bash
./run.sh
