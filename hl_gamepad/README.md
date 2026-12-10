# hl_gamepad

Normalized controller input, radial and axial stick deadzones, Linux `evdev` support, Windows XInput dynamic probing, and multi-slot `GamepadManager` with virtual event injection for H. Licensed under Apache-2.0.

## Features

- **Normalized Controller Model (`src/lib.hln`, `src/buttons.hln`):** `GamepadButtons` enum and bitmask constants (`btn_a`, `btn_b`, `btn_x`, `btn_y`, `btn_lb`, `btn_rb`, `btn_back`, `btn_start`, `btn_guide`, `btn_ls`, `btn_rs`, `btn_dpad_up`/`down`/`left`/`right`), `GamepadState` (`lx`, `ly`, `rx`, `ry`, `lt`, `rt`, `buttons`, `prev_buttons`, `connected`, `vendor`, `product`, `name`), `is_down()`, `just_pressed()`, `just_released()`, and `DeadzoneConfig` (radial, axial, outer threshold, and trigger deadzone scaling).
- **Linux `evdev` Backend (`src/evdev_linux.hln`):** Opens `/dev/input/event0..event31` (`O_RDONLY | O_NONBLOCK`), decodes 24-byte `struct input_event` records, defines `EVIOCGNAME`, `EVIOCGID`, `EVIOCGABS`, `EVIOCSFF`, and `FF_RUMBLE` constants, normalizes axes via `AbsInfo` (`min..max`), maps gamepad buttons and `ABS_HAT0X`/`ABS_HAT0Y`, and builds 48-byte `ff_effect` rumble packets (`O_RDWR | O_NONBLOCK` required when writing force feedback to hardware).
- **Windows XInput Probe (`src/xinput_win.hln`):** Dynamically probes and loads `xinput1_4.dll` (with fallback to `xinput9_1_1.dll`, `xinput9_1_0.dll`, `xinput1_3.dll`) via `std/ffi` (`XInputGetState`, `XInputSetState`) without crashing on missing DLLs or non-Windows hosts, and decodes/encodes 16-byte `XINPUT_STATE` and 4-byte `XINPUT_VIBRATION` buffers on all platforms.
- **Multi-Slot `GamepadManager` (`src/lib.hln`):** Supports 1..16 slots (default 4) with `feed_evdev_bytes`, `feed_xinput_bytes`, `poll`, `set_rumble`, `set_deadzone`, `set_abs_info`, and opt-in OS device scanning (`scan_devices`). Raw `evdev` and XInput axes preserve hardware polarity (`min..max` mapped directly to `[-1.0, 1.0]`).

## Usage

```h
import "hl_gamepad" as gp

def example() -> Void
  mgr = gp.GamepadManager.new(4)
  defer mgr.close()

  _ = mgr.connect_virtual(0, "Virtual Pad", 0x045E, 0x028E)
  mgr.poll()
  st = mgr.state(0)
  if st.just_pressed(gp.btn_a)
    _ = mgr.set_rumble(0, 0.5.to_f32, 0.25.to_f32, 200)
  end
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
