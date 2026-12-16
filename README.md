# esphome-esp-video

## Purpose
Video for ESPHome: MIPI-CSI cameras with the hardware JPEG and H.264 encoders, RTSP, the display's video output (JPEG
straight into the frame buffer), an AVI player, screenshots and screencasts, a stream receiver for Home Assistant,
pictures / controls / queues for every media player, and apps that do not fight over the screen.

## How it works
`mipi_csi` runs a camera sensor on the P4's CSI port (control over I2C / SCCB) and encodes frames with the hardware
JPEG or H.264 encoder for `camera` clients and `rtsp_server`. The display's video output (LVGL `video_output:`)
decodes JPEG frames in hardware straight into the frame buffer of a MIPI DSI display with scanout
(esphome-mipi-display), beside or instead of LVGL; the camera, `avi` player, `stream_receiver` and `screen_capture`
use it. Files go through the storage worker (esphome-storage-interface); `apps` stops the apps a started one is
interlocked with.

## Quick start
Chips: ESP32-P4

Needs: [esphome-esp32-platform](https://github.com/p1ngb4ck/esphome-esp32-platform),
[esphome-mipi-display](https://github.com/p1ngb4ck/esphome-mipi-display),
the lvgl topic [esphome-lvgl](https://github.com/p1ngb4ck/esphome-lvgl)

```yaml
external_components:
  - source: github://p1ngb4ck/esphome-esp-video@main
    components: [apps, avi, camera, camera_encoder, media_player, mipi_csi, online_image, rtsp_server,
                 runtime_image, screen_capture, stream_receiver]
  - source: github://p1ngb4ck/esphome-esp32-platform@main
    components: [esp32]
  - source: github://p1ngb4ck/esphome-mipi-display@main
    components: [display]
  - source: github://p1ngb4ck/esphome-lvgl@main
    components: [lvgl]
i2c: {sda: GPIO7, scl: GPIO8}
mipi_csi:
  name: Camera
  sensor: OV5647
  sccb_frequency: 400kHz
```

Use your board's pins. avi / pictures: `storage` of esphome-storage-interface; relays: esphome-relay-link.

## Main options
| Option | What it does | Default |
|---|---|---|
| `mipi_csi` [`sensor`][o-csi] | the camera sensor (OV5647, OV02C10, SC2336 ...) | required |
| `mipi_csi` [`sccb_frequency`][o-csi] | I2C frequency of the sensor's control bus | required |
| `mipi_csi` [`resolution` / `framerate`][o-csi] | one the sensor offers / 1-60 | sensor's / `10 fps` |
| `mipi_csi` [`encoder`][o-csi] | `type: jpeg` or `type: h264` | `jpeg` |
| `rtsp_server` [`format`][o-rtsp] | `MJPEG` or `H264` | `MJPEG` |
| `lvgl` [`video_output: canvases`][o-vo] | 1-2 LVGL canvases the video appears in | required |
| `avi` [`display_id` / `speaker`][o-avi] | display (video output) / sound output of the AVI player | required / - |
| `avi` [`audio_codecs`][o-avi] | `pcm`, `mp3`, `flac` | `[pcm]` |
| `screen_capture` [`screenshot_directory`][o-sc] | storage folder for screenshots | required |
| `apps` [`interlock`][o-apps] | apps stopped when this one starts | `[]` |
| media player [`pictures` / `controls` / `queue`][o-mp] | slideshows, on-screen bar, play queue | - |

[o-csi]: CONFIGURATION.md#mipi_csi
[o-rtsp]: CONFIGURATION.md#camera-encoder-and-rtsp_server
[o-vo]: CONFIGURATION.md#lvgl-video_output
[o-avi]: CONFIGURATION.md#avi
[o-sc]: CONFIGURATION.md#screen_capture
[o-sr]: CONFIGURATION.md#stream_receiver
[o-apps]: CONFIGURATION.md#apps
[o-mp]: CONFIGURATION.md#media-player-options
[o-oi]: CONFIGURATION.md#online_image-from-a-path

## Catalog
Components (folder on `main` - options):
- [`apps`][c-apps] - [apps][o-apps]
- [`avi`][c-avi] - [avi][o-avi]
- [`camera`][c-camera] - [camera encoder][o-rtsp]
- [`camera_encoder`][c-camera_encoder] - [camera encoder][o-rtsp]
- [`media_player`][c-media_player] - [media player options][o-mp]
- [`mipi_csi`][c-mipi_csi] - [mipi_csi][o-csi]
- [`online_image`][c-online_image] - [online_image from a path][o-oi]
- [`rtsp_server`][c-rtsp_server] - [rtsp_server][o-rtsp]
- [`runtime_image`][c-runtime_image] - JPEG decoder per chip (no options of its own)
- [`screen_capture`][c-screen_capture] - [screen_capture][o-sc]
- [`stream_receiver`][c-stream_receiver] - [stream_receiver][o-sr]
- LVGL `video_output` (`display` part in esphome-mipi-display, `lvgl` part in the lvgl topic esphome-lvgl) -
  [LVGL video_output][o-vo]

[c-apps]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/apps
[c-avi]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/avi
[c-camera]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/camera
[c-camera_encoder]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/camera_encoder
[c-media_player]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/media_player
[c-mipi_csi]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/mipi_csi
[c-online_image]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/online_image
[c-rtsp_server]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/rtsp_server
[c-runtime_image]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/runtime_image
[c-screen_capture]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/screen_capture
[c-stream_receiver]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main/components/stream_receiver

Branches:
- [main][b-main] (the whole topic)
- [pr/api-camera-jpeg-only][b-1], [pr/apps][b-2], [pr/avi][b-3], [pr/avi-media-player][b-4]
- [pr/camera-encoder-h264][b-5], [pr/camera-encoder-option][b-6]
- [pr/display-video-output][b-7], [pr/display-video-output-page-draw][b-8], [pr/display-video-output-rows][b-9]
- [pr/esp32-require-h264-encoder][b-10], [pr/esp32-require-hw-jpeg][b-11], [pr/media-player-options][b-12]
- [pr/mipi-csi][b-13], [pr/mipi-csi-controls][b-14], [pr/mipi-csi-define][b-15], [pr/mipi-csi-direct-frames][b-16]
- [pr/mipi-csi-esp-ipa][b-17], [pr/mipi-csi-exposure-settle][b-18], [pr/mipi-csi-h264][b-19]
- [pr/mipi-csi-hw-jpeg][b-20], [pr/mipi-csi-log-name][b-21], [pr/mipi-csi-on-demand][b-22]
- [pr/mipi-csi-ov02c10][b-23], [pr/mipi-csi-video-output][b-24], [pr/online-image-path-source][b-25]
- [pr/rtsp-server-h264][b-26], [pr/runtime-image-jpeg-decoder][b-27], [pr/screen-capture][b-28]
- [pr/stream-receiver][b-29]

[b-main]: https://github.com/p1ngb4ck/esphome-esp-video/tree/main
[b-1]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/api-camera-jpeg-only
[b-2]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/apps
[b-3]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/avi
[b-4]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/avi-media-player
[b-5]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/camera-encoder-h264
[b-6]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/camera-encoder-option
[b-7]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/display-video-output
[b-8]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/display-video-output-page-draw
[b-9]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/display-video-output-rows
[b-10]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/esp32-require-h264-encoder
[b-11]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/esp32-require-hw-jpeg
[b-12]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/media-player-options
[b-13]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi
[b-14]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-controls
[b-15]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-define
[b-16]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-direct-frames
[b-17]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-esp-ipa
[b-18]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-exposure-settle
[b-19]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-h264
[b-20]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-hw-jpeg
[b-21]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-log-name
[b-22]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-on-demand
[b-23]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-ov02c10
[b-24]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/mipi-csi-video-output
[b-25]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/online-image-path-source
[b-26]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/rtsp-server-h264
[b-27]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/runtime-image-jpeg-decoder
[b-28]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/screen-capture
[b-29]: https://github.com/p1ngb4ck/esphome-esp-video/tree/pr/stream-receiver

Needed topic repos:
- [esphome-esp32-platform](https://github.com/p1ngb4ck/esphome-esp32-platform): `esp32` (IDF component override
  path, `require_hw_jpeg()`, `require_h264_encoder()`).
- [esphome-mipi-display](https://github.com/p1ngb4ck/esphome-mipi-display): `display` (video output, DSI scanout),
  `mipi`, `mipi_dsi`.
- [esphome-lvgl](https://github.com/p1ngb4ck/esphome-lvgl) (lvgl topic): `lvgl` (`video_output:`, color depth 32).
- [esphome-network](https://github.com/p1ngb4ck/esphome-network): `api` (camera images only as JPEG).
- [esphome-storage-interface](https://github.com/p1ngb4ck/esphome-storage-interface): `storage` (avi, pictures,
  screen_capture, online_image paths).
- [esphome-relay-link](https://github.com/p1ngb4ck/esphome-relay-link): `relay_link` (media player options,
  screen_capture, stream_receiver).
- [esphome-storage-drivers](https://github.com/p1ngb4ck/esphome-storage-drivers): `esp_ldo` (with `mipi_dsi`).
- [esphome-audio](https://github.com/p1ngb4ck/esphome-audio): `speaker` for the sound of avi / stream_receiver.

All topics together: `github://p1ngb4ck/esphome@dev`.

---

# Detailed version

Video for ESPHome on the ESP32-P4: MIPI-CSI cameras with the hardware JPEG and H.264 encoders, RTSP streaming, the
display's **video output** (hardware JPEG decoding straight into the display's frame buffer, beside or instead of
LVGL), an AVI player with sound, screenshots and screencasts of the UI, a stream receiver for a desktop / browser
streamed from Home Assistant, pictures, slideshows, play queues and on-screen controls for every media player, and
an app structure that keeps apps from fighting over the screen.

Base: ESPHome `dev` at `994a87176f`.

## Examples

A MIPI-CSI camera shown in LVGL and streamed over RTSP:

```yaml
external_components:
  - source: github://p1ngb4ck/esphome-esp-video@main
    components: [camera, camera_encoder, mipi_csi, rtsp_server]
  - source: github://p1ngb4ck/esphome-esp32-platform@main
    components: [esp32]
  - source: github://p1ngb4ck/esphome-mipi-display@main
    components: [display, mipi, mipi_dsi]
  - source: github://p1ngb4ck/esphome-lvgl@main
    components: [lvgl]

i2c:
  sda: GPIO7
  scl: GPIO8

mipi_csi:
  name: Camera
  sensor: OV5647
  resolution: 1280x720
  sccb_frequency: 400kHz
  encoder:
    type: h264
  lvgl_id: lvgl_main

rtsp_server:
  format: H264
```

`lvgl_main` is an `lvgl` with `video_output:` on a `mipi_dsi` display with scanout (as below; display config:
esphome-mipi-display, with `esp_ldo` of esphome-storage-drivers). Use your board's pins.

An AVI player that plays MJPEG videos through the video output:

```yaml
external_components:
  - source: github://p1ngb4ck/esphome-esp-video@main
    components: [avi, media_player]
  - source: github://p1ngb4ck/esphome-storage-interface@main
    components: [storage]

lvgl:
  id: lvgl_main
  video_output:
    canvases: [video_canvas]

media_player:
  - platform: avi
    id: video_player
    display_id: main_display
    speaker: main_speaker
    audio_codecs: [pcm, mp3]
```

`avi` reads files through `storage` (configure `storage:` and a mounted storage); `main_display`, `video_canvas` and
`main_speaker` are the ids of your display, LVGL canvas and speaker.

## More

**[CONFIGURATION.md](CONFIGURATION.md)**: every option - `mipi_csi` (sensors, formats, encoder, flip, clocks),
`camera` encoder, `rtsp_server`, LVGL `video_output`, `avi`, `screen_capture`, `stream_receiver`, `apps`, the media
player's `pictures` / `controls` / `queue` / `extended_api_services`, `online_image` from a storage path.

## Branches

One branch per change; `main` contains every branch. Base: ESPHome `dev` at `994a87176f`. The video output builds on
the display topic's scanout ([esphome-mipi-display](https://github.com/p1ngb4ck/esphome-mipi-display)
`pr/mipi-dsi-scanout`) and LVGL's color depth 32 ([esphome-lvgl](https://github.com/p1ngb4ck/esphome-lvgl)
`pr/lvgl-color-depth-32`). `pr/display-video-output` is also based on `pr/lvgl-remote-input` (esphome-lvgl); that is
branch history, no esp-video code uses it.

Per branch: change; needs; chips.

- `pr/esp32-require-hw-jpeg`: esp32 `require_hw_jpeg()`: the JPEG codec for the chip (P4 hardware JPEG, S2 / S3
  esp_new_jpeg, others JPEGDEC); needs -; all.
- `pr/runtime-image-jpeg-decoder`: runtime_image: the JPEG decoder on the selected backend; needs
  `pr/esp32-require-hw-jpeg`; all.
- `pr/online-image-path-source`: online_image: `url` or `path`, a local path through the storage interface; needs
  `pr/storage`; all.
- `pr/camera-encoder-h264`: camera, camera_encoder: H.264 streams on the P4's hardware encoder; needs -; P4.
- `pr/api-camera-jpeg-only`: api: camera images to clients only when JPEG; needs `pr/camera-encoder-h264`; all.
- `pr/rtsp-server-h264`: rtsp_server: H.264 streams (RFC 6184), any camera; needs `pr/camera-encoder-h264`; P4
  (H.264).
- `pr/mipi-csi`: mipi_csi: the MIPI-CSI camera of esphome/esphome#19480; needs -; P4.
- `pr/mipi-csi-on-demand` ... `pr/mipi-csi-hw-jpeg`: mipi_csi: on demand with the caller's memory, esp_ipa, image
  controls and flips, direct frames, exposure settling, H.264, the OV02C10, `USE_MIPI_CSI`, the hardware JPEG codec;
  each branch contains the one before it; needs `pr/mipi-csi`, `pr/esp32-idf-component-override-path`; P4.
- `pr/esp32-require-h264-encoder`: esp32 `require_h264_encoder()`; needs `pr/esp32-require-hw-jpeg`,
  `pr/camera-encoder-h264`; P4.
- `pr/camera-encoder-option`: camera, mipi_csi: the encoder a camera option (`encoder: jpeg | h264`); needs
  `pr/esp32-require-h264-encoder`, `pr/mipi-csi-hw-jpeg`; P4.
- `pr/avi`: avi: AVI demuxer, muxer, read-ahead file reader on the storage worker; needs `pr/storage`; all.
- `pr/display-video-output`: display, lvgl: `display::VideoOutput` - JPEG frames straight into the scanout, LVGL
  `video_output:` (1-2 canvases), page mode, the camera scanout layer, frame capture; needs `pr/mipi-dsi-scanout`,
  `pr/lvgl-color-depth-32`, `pr/lvgl-remote-input`, `pr/esp32-require-hw-jpeg`; P4.
- `pr/display-video-output-page-draw`: display: page draw calls (`page_rect`, `page_fill`, `page_pixels`,
  `page_copy`, `page_read`, `page_show`, `page_bpp`, `canvas_point`); needs `pr/display-video-output`; P4.
- `pr/display-video-output-rows`: display: `open_rows`, `rows_begin` / `rows_end` for a writer of its own,
  `rotation()`, `display()`; needs `pr/display-video-output-page-draw`; P4.
- `pr/avi-media-player`: avi: media_player platform (MJPEG through the video output, PCM / MP3 / FLAC sound,
  playlist, network streams); needs `pr/avi`, `pr/display-video-output`; P4.
- `pr/screen-capture`: screen_capture: screenshots and screencasts of what LVGL shows; needs `pr/avi`,
  `pr/display-video-output`, and `relay_link` (AUTO_LOAD; esphome-relay-link); P4.
- `pr/apps`: apps: app structure with interlock (`apps.start` / `stop` / `is_running`); needs -; all.
- `pr/mipi-csi-video-output`: mipi_csi: runtime resolutions, frames through the video output; needs
  `pr/camera-encoder-option`, `pr/display-video-output`; P4.
- `pr/stream-receiver`: stream_receiver: media_player platform for a stream from Home Assistant (screen rectangles
  into a page canvas, sound, touches, AVI through the avi player); needs `pr/avi-media-player`, and `relay_link`
  (AUTO_LOAD; esphome-relay-link); P4.
- `pr/media-player-options`: media_player: `pictures`, `controls`, `queue`, `extended_api_services` for every media
  player; needs `pr/display-video-output-rows`, `pr/online-image-path-source`, `pr/relay-link`; all (LVGL parts: P4).

`pr/storage` is in [esphome-storage-interface](https://github.com/p1ngb4ck/esphome-storage-interface),
`pr/esp32-idf-component-override-path` in [esphome-esp32-platform](https://github.com/p1ngb4ck/esphome-esp32-platform),
`pr/relay-link` in [esphome-relay-link](https://github.com/p1ngb4ck/esphome-relay-link), `pr/mipi-dsi-scanout` in
esphome-mipi-display, the `lvgl` parts of `pr/mipi-dsi-scanout`, `pr/lvgl-color-depth-32` and `pr/lvgl-remote-input`
in the lvgl topic [esphome-lvgl](https://github.com/p1ngb4ck/esphome-lvgl). usb_uvc's video output part
is `pr/usb-uvc-video-output` in [esphome-usb-drivers](https://github.com/p1ngb4ck/esphome-usb-drivers).

All topics together: `github://p1ngb4ck/esphome@dev`. `external_components` replaces components only; the ESPHome
core of the build host stays as installed.

## License

- ESPHome's own files, also where this repository changes them: the [ESPHome License](LICENSE) (MIT for the Python
  code and everything else, GPLv3 for the C++ runtime files).
- New files written for this repository (new components, their code, tests and documentation): MIT,
  [LICENSE-MIT](LICENSE-MIT).
- Third-party code keeps its own licence:
  - `mipi_csi/ov02c10/`: Espressif OV02C10 driver, Apache-2.0.

## Thanks

`mipi_csi` is built on Horstexplorer's MIPI-CSI camera component
([esphome/esphome#19480](https://github.com/esphome/esphome/pull/19480)) - thank you for opening the door to
cameras on the ESP32-P4. Thank you, Mallow ([youkorr](https://github.com/youkorr)): the camera and the dashboard
build on your ESP32-P4 work, and the extra OV02C10 resolutions come from your esp_video. The OV02C10 driver and
esp_ipa are Espressif's (Apache-2.0). Everyone this project builds on:
[ATTRIBUTIONS.md](https://github.com/p1ngb4ck/esphome/blob/dev/ATTRIBUTIONS.md).

## Branch structure

Every branch holds only this topic's components in `components/` (for `external_components`); the ESPHome core and
every other component come from the installed ESPHome or from the topic repos named above. Each `pr/` branch holds
one part of this topic and says in its `BRANCH.md` what it is based on; `main` holds all of them. The display / lvgl
parts of the `pr/display-video-output*` branches are in esphome-mipi-display / esphome-lvgl, the esp32 parts of
`pr/esp32-require-*` in esphome-esp32-platform, the api part of `pr/api-camera-jpeg-only` in esphome-network.

- `pr/api-camera-jpeg-only`: `pr/camera-encoder-h264`
- `pr/apps`: upstream only
- `pr/avi`: `pr/storage` of p1ngb4ck/esphome-storage-interface
- `pr/avi-media-player`: `pr/avi`, `pr/display-video-output`
- `pr/camera-encoder-h264`: upstream only
- `pr/camera-encoder-option`: `pr/esp32-require-h264-encoder`, `pr/mipi-csi-hw-jpeg`
- `pr/display-video-output`: `pr/esp32-require-hw-jpeg`, `pr/lvgl-remote-input` and `pr/lvgl-color-depth-32` of
  p1ngb4ck/esphome-lvgl, `pr/mipi-dsi-scanout` of p1ngb4ck/esphome-mipi-display
- `pr/display-video-output-page-draw`: `pr/display-video-output`
- `pr/display-video-output-rows`: `pr/display-video-output-page-draw`
- `pr/esp32-require-h264-encoder`: `pr/camera-encoder-h264`, `pr/esp32-require-hw-jpeg`
- `pr/esp32-require-hw-jpeg`: upstream only
- `pr/media-player-options`: `pr/display-video-output-rows`, `pr/online-image-path-source`, `pr/relay-link` of
  p1ngb4ck/esphome-relay-link
- `pr/mipi-csi`: upstream only
- `pr/mipi-csi-controls`: `pr/mipi-csi-esp-ipa`
- `pr/mipi-csi-define`: `pr/mipi-csi-ov02c10`
- `pr/mipi-csi-direct-frames`: `pr/mipi-csi-controls`
- `pr/mipi-csi-esp-ipa`: `pr/mipi-csi-on-demand`
- `pr/mipi-csi-exposure-settle`: `pr/mipi-csi-log-name`
- `pr/mipi-csi-h264`: `pr/camera-encoder-h264`, `pr/mipi-csi-exposure-settle`
- `pr/mipi-csi-hw-jpeg`: `pr/esp32-require-hw-jpeg`, `pr/mipi-csi-define`
- `pr/mipi-csi-log-name`: `pr/mipi-csi-direct-frames`
- `pr/mipi-csi-on-demand`: `pr/mipi-csi`, `pr/esp32-idf-component-override-path` of
  p1ngb4ck/esphome-esp32-platform
- `pr/mipi-csi-ov02c10`: `pr/mipi-csi-h264`
- `pr/mipi-csi-video-output`: `pr/camera-encoder-option`, `pr/display-video-output`
- `pr/online-image-path-source`: `pr/storage` of p1ngb4ck/esphome-storage-interface
- `pr/rtsp-server-h264`: `pr/camera-encoder-h264`
- `pr/runtime-image-jpeg-decoder`: `pr/esp32-require-hw-jpeg`
- `pr/screen-capture`: `pr/avi`, `pr/display-video-output` (the `relay_link` need is not in its `BRANCH.md` yet)
- `pr/stream-receiver`: `pr/avi-media-player` (the `relay_link` need is not in its `BRANCH.md` yet)
