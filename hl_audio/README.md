# hl_audio

Pure-H audio DSP primitives, RIFF/WAVE codecs, thread-safe ring buffer, software multi-voice mixer, and dynamic OS audio output sinks via `std/ffi`. Licensed under Apache-2.0.

## Features

- **Sample DSP (`src/sample.hln`, `src/lib.hln`):** `f32_to_s16`, `s16_to_f32`, batch slice/array conversions, NaN-safe sample clipping (`clamp_sample`, `clip_f32_inplace`, `clip_f32_copy`), constant-power mono-to-stereo panning (`pan_mono_to_stereo`), linear stereo balance (`pan_stereo`), and linear interpolation resampling (`resample_linear_f32`, streaming `LinearResampler`).
- **RIFF/WAVE Codec (`src/wav.hln`, `src/lib.hln`):** `wav_encode_pcm16`, `wav_encode_f32`, and `wav_decode` with strict RIFF/chunk bounds checks. Decodes uncompressed PCM (8/16/24/32-bit), IEEE float (32/64-bit), and `WAVE_FORMAT_EXTENSIBLE` PCM/float files up to 32 channels and 768 kHz; compressed formats are rejected.
- **Ring Buffer & Software Mixer (`src/lib.hln`):** Thread-safe `AudioRing` (`write_frames`, `read_frames`, `read_frames_padded`, `peek_frames`, `skip_frames`, `clear`) and multi-voice `AudioMixer` / `AudioVoice` (`clip`, `gain`, `pan`, `loop`, `play`, `pause`, `stop`, `mix_interleaved_f32`, `mix_interleaved_s16`) with automatic linear resampling per voice.
- **Output Sinks (`src/sink.hln`, `src/lib.hln`):**
  - Headless `NullAudioDevice` (`open_null`, `write_frames`, `write_frames_s16`, `frames_written` counter, optional sample capture).
  - Linux dynamic sinks via `std/ffi`: PulseAudio (`libpulse-simple.so.0`: `pa_simple_new`/`write`/`drain`/`free`) and ALSA (`libasound.so.2`: `snd_pcm_open`/`set_params`/`writei`/`close`, with S16 fallback).
  - Windows dynamic sinks via `std/ffi`: `winmm.dll` (`waveOutOpen`/`PrepareHeader`/`Write`/`UnprepareHeader`/`Close`) plus `probe_wasapi` (`ole32.dll`/`mmdevapi.dll` entrypoint check; COM client loop not implemented).
  - macOS dynamic probe via `std/ffi`: `probe_audiotoolbox` checks `AudioToolbox.framework/AudioToolbox` (`AudioQueue*` symbols; CoreFoundation runloop playback is not implemented).
  - Missing libraries or unavailable audio daemons return `Result.err(...)` cleanly without crashing.

## Usage

```h
import "hl_audio" as audio

def example() -> Void
  samples: Array[F32] = [0.0.to_f32, 0.25.to_f32, 0.5.to_f32, 0.25.to_f32]
  clip = audio.AudioClip.new(samples, 48000, 1)

  mx = audio.AudioMixer.new(48000, 2)
  v = mx.add_clip(clip, 0.8.to_f32, -0.5.to_f32, false)
  v.play()

  match audio.open_null(48000, 2)
  when .ok(dev)
    buf = StaticArray[F32, 8].zero()
    _ = mx.mix_interleaved_f32(buf.as_slice)
    _ = dev.write_frames(buf.as_slice)
    dev.close()
  when .err(_)
  end
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
