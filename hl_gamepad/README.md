# hl_gamepad

[![License](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](LICENSE)

Normalized controller input, radial and axial stick deadzones, SDL2/SDL3 `gamecontrollerdb.txt` controller mapping, USB HID report decoders with IMU and battery telemetry, Linux/FreeBSD `evdev` support, Windows XInput dynamic probing, macOS IOKit probing, named action/chord/repeat mapping, and multi-slot `GamepadManager` for H. Licensed under Apache-2.0.

## Features

- **Normalized Controller Model (`src/state.hln`, `src/buttons.hln`, `src/lib.hln`):** `GamepadButtons` enum and bitmask constants (`btn_a`, `btn_b`, `btn_x`, `btn_y`, `btn_lb`, `btn_rb`, `btn_back`, `btn_start`, `btn_guide`, `btn_ls`, `btn_rs`, `btn_dpad_up`/`down`/`left`/`right`), `GamepadState` (sticks `lx`/`ly`/`rx`/`ry`, triggers `lt`/`rt`, button edge masks, device metadata, 6-axis IMU `gyro_x/y/z` in rad/s and `accel_x/y/z` in g, `has_imu`, `battery_pct`, `charging`), `is_down()`, `just_pressed()`, `just_released()`, and `@[nogc]` `DeadzoneConfig` (radial, axial, outer threshold, and trigger deadzone scaling).
- **SDL2/SDL3 `gamecontrollerdb.txt` Mapping (`src/mapping.hln`):** `sdl_guid_from_ids()`, `parse_mapping_line()` supporting buttons (`bN`), axes (`aN`, `aN~`, `+aN`, `aN-`), hats (`hN.M`), and `platform:` tags, `MappingDb` pre-loaded with standard Linux/Windows/macOS mappings for Xbox 360, Xbox One/Series, DualShock 4, DualSense, Nintendo Switch Pro, Steam Deck, and 8BitDo Pro 2, plus `@[nogc]` `apply_raw_state()`.
- **USB HID Decoders & macOS IOKit Probe (`src/hid_macos.hln`):** Portable `@[nogc]` decoders for generic 8-byte USB HID gamepads (`decode_hid_generic_report`), 64-byte Sony DualSense USB report `0x01` (`decode_dualsense_usb_report`), and 64-byte Sony DualShock 4 USB report `0x01` (`decode_dualshock4_usb_report`) including gyro, accelerometer, and battery/charging telemetry, plus dynamic `dlopen`-based `probe_macos_iokit()` under `@[cfg(macos)]`.
- **Action, Chord & Repeat Mapping (`src/actions.hln`):** `InputMap`, `ActionBinding`, and `ActionState` for binding named actions to single buttons, multi-button chords (`btn_mask`), trigger thresholds, or directional stick axes, with `update(state, dt_ms)` tracking `active`, `just_pressed`, `just_released`, `repeated` (configurable delay/interval), `held_ms`, and analog `value`.
- **Linux & FreeBSD `evdev` Backend (`src/evdev_linux.hln`):** Opens `/dev/input/event0..event31` (`O_RDONLY | O_NONBLOCK`), decodes 24-byte `struct input_event` records, defines OS-accurate `EVIOCGNAME`, `EVIOCGID`, `EVIOCGABS`, `EVIOCSFF`, and `FF_RUMBLE` ioctl constants, normalizes axes via `AbsInfo`, maps gamepad buttons and hats, and builds 48-byte `ff_effect` rumble packets.
- **Windows XInput Probe (`src/xinput_win.hln`):** Dynamically probes and loads `xinput1_4.dll` (falling back to `xinput9_1_1.dll`, `xinput9_1_0.dll`, `xinput1_3.dll`) via `std/ffi`, and encodes/decodes 16-byte `XINPUT_STATE` and 4-byte `XINPUT_VIBRATION` buffers on all platforms.
- **Multi-Slot `GamepadManager` (`src/lib.hln`):** Manages 1..16 slots (default 4) with `feed_evdev_bytes`, `feed_xinput_bytes`, `feed_hid_report`, `mapping_db`, `poll`, `set_rumble`, `set_deadzone`, `set_abs_info`, and OS device scanning (`scan_devices`).

## Usage

```h
import "hl_gamepad" as gp

def example() -> Void
  mgr = gp.GamepadManager.new(4)
  defer mgr.close()

  imap = gp.InputMap.new(350, 80)
  imap.bind_button("jump", gp.btn_a)
  imap.bind_chord("special", gp.btn_lb | gp.btn_rb)
  imap.bind_trigger("fire", gp.GamepadAxis.rt, 0.25.to_f32)

  _ = mgr.connect_virtual(0, "Virtual Pad", 0x045E, 0x028E)
  mgr.poll()
  st = mgr.state(0)
  imap.update(st, 16)
  if imap.just_pressed("jump")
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
