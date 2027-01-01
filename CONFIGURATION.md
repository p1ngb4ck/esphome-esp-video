# Configuration reference

The first steps are in [README.md](README.md). Video features need the ESP32-P4 (hardware JPEG / H.264, PPA, MIPI
DSI / CSI) and PSRAM.

- [`mipi_csi`](#mipi_csi) - MIPI-CSI cameras
- [`mipi_csi_model`](#mipi_csi_model) - the camera's sensor as a block of its own
- [`camera` encoder, `rtsp_server`](#camera-encoder-and-rtsp_server)
- [LVGL `video_output`](#lvgl-video_output)
- [`avi`](#avi) - AVI media player
- [`screen_capture`](#screen_capture)
- [`stream_receiver`](#stream_receiver)
- [`apps`](#apps)
- [Media player options](#media-player-options) - pictures, controls, queue, extended API services
- [`online_image` from a path](#online_image-from-a-path)
- [`file` image platform](#file-image-platform) - compressed pictures in the firmware

## `mipi_csi`

A MIPI-CSI camera as a `camera` entity (`name`, ...). Needs `i2c:` (SCCB) and `psram:`; together with a `mipi_dsi`
display also `execute_from_psram: true` under `esp32: framework: advanced:`.

| Option | Default | Description |
|---|---|---|
| `sensor` | - | Built in: `GC2053`, `GC2145`, `GC2607`, `GC4053`, `LT6911`, `MIRA220`, `MIT245`, `OS02N10`, `OS04C10`, `OV02C10`, `OV2710`, `OV5640`, `OV5645`, `OV5647`, `OV9281`, `SC035HGS`, `SC121AT`, `SC132GS`, `SC1346`, `SC202CS`, `SC2331`, `SC2336`, `SC2337P`, `STI2250`, `TC358743`. Another name works when its driver comes from another IDF component. Without it the drivers come from `mipi_csi_model`. |
| `resolution` | the sensor's default | `WIDTHxHEIGHT`, one the sensor offers. With `lvgl_id` the default is the smallest whole picture that fills the screen. |
| `pixel_format` | `RGB565` | `RGB565`, `RGB888`, `YUV422`, `YUV420`, `GRAYSCALE`. H.264 takes `YUV420` on every chip revision, `RGB565` and `YUV422` from v3.0. With `lvgl_id`: LVGL's color depth or `YUV420`. |
| `framerate` | `10 fps` | 1-60. |
| `jpeg_quality` | `40` | 10-100, the hardware JPEG encoder. |
| `encoder` | `jpeg` | `type: jpeg` or `type: h264` (`bitrate` 2000000, `gop` 30, `fps` 30, `qp_min` 25, `qp_max` 40). |
| `frame_buffer_count` | `3` | 2-4. |
| `sccb_frequency` | required | I2C frequency of the sensor's control bus, 10 kHz - 1 MHz. |
| `i2c_id` | the only bus | The sensor's I2C bus. |
| `reset_pin` / `power_pin` | - | Sensor reset / power-down pins. |
| `external_clock` | - | A clock the P4 generates for the sensor: `pin` (required), `frequency` (`24MHz`, 6-40 MHz). |
| `init_ldo` | `true` | Power the MIPI PHY from the P4's LDO. |
| `horizontal_flip` / `vertical_flip` | the sensor's | Mirror the image. |
| `lvgl_id` | - | Show the frames through LVGL's `video_output`. |
| `on_stream_start` / `on_stream_stop` | - | A client started / stopped streaming. |
| `on_image` | - | A picture was taken. |

```yaml
mipi_csi:
  name: Camera
  sensor: OV02C10
  resolution: 1280x720
  framerate: 30 fps
  sccb_frequency: 400kHz
  external_clock:
    pin: GPIO11
    frequency: 24MHz
  encoder:
    type: h264
    bitrate: 3000000
```

## `mipi_csi_model`

Gives a `mipi_csi` without a `sensor` its sensor from outside the `mipi_csi` block (the package system loads it this
way). One entry per camera: with several the last one counts.

```yaml
mipi_csi:
  id: csi_camera
  name: Camera
  sccb_frequency: 400kHz

mipi_csi_model:
  - model: OV5647
```

| Option | Default | Description |
|---|---|---|
| `model` | required | A built-in sensor of `mipi_csi`. |
| `camera_id` | the only one | The `mipi_csi` camera. |

## Camera encoder and `rtsp_server`

Every camera with an `encoder` option (`mipi_csi`, `usb_uvc`) streams JPEG or H.264. `rtsp_server` takes
`format: MJPEG` (default) or `H264` (RFC 6184); H.264 needs a camera with `encoder: type: h264`. `camera_source` (`CSI`,
default, or `USB`) picks the camera when there are two. API clients get camera images only as JPEG.

## LVGL `video_output`

The display's video output: hardware JPEG decoding straight into the display's frame buffers, shown in LVGL
canvases. Part of `lvgl` in [esphome-lvgl](https://github.com/p1ngb4ck/esphome-lvgl). Needs a MIPI DSI display with
scanout (`frame_buffers`, esphome-mipi-display).

| Option | Default | Description |
|---|---|---|
| `canvases` | required | 1-2 LVGL canvases the video appears in (they follow the frame size), each with `external_buffer: true`. |
| `min_fps` | `25` | Lowest frame rate the output plans for. |

```yaml
lvgl:
  video_output:
    canvases: [video_canvas]
  pages:
    - id: video_page
      widgets:
        - canvas:
            id: video_canvas
            width: 1024
            height: 600
            external_buffer: true
```

## `avi`

A media player for AVI files and streams: MJPEG video through the video output, PCM / MP3 / FLAC sound to a
speaker.

| Option | Default | Description |
|---|---|---|
| `display_id` | required | The display (video output). |
| `speaker` | - | The sound output. |
| `buffer_size` | `2MB` | Read-ahead ring buffer in PSRAM, 256 KB - 16 MB. |
| `frame_size` | `512kB` | Largest video frame, 64 KB - 2 MB. |
| `audio_codecs` | `[pcm]` | Codecs built in: `pcm`, `mp3`, `flac`. |
| `audio_latency` | `0ms` | Delay of the sound path to compensate (a time, or a lambda returning milliseconds, e.g. a Bluetooth speaker's delay). |

Plus the media player options below (`pictures`, `controls`, `queue`, ...). Files are read through the storage
worker (`file://` paths and plain paths); HTTP streams too. A paused file on a storage is closed and goes on at
the exact position.

```yaml
media_player:
  - platform: avi
    id: video_player
    name: Video
    display_id: main_display
    speaker: main_speaker
    audio_codecs: [pcm, mp3]
    controls:
      lvgl_id: lvgl_main
```

## `screen_capture`

Screenshots (JPEG) and screencasts (AVI, MJPEG + sound) of what LVGL shows.

| Option | Default | Description |
|---|---|---|
| `screenshot_directory` | - | Storage folder for screenshots. |
| `screencast_directory` | the screenshots' | Storage folder for screencasts. |
| `jpeg_quality` | `80` | 1-100. |
| `fps` | `25` | Screencast frame rate, 1-30. |
| `target` | `local` | Screencasts to `local` files, the `relay` (Home Assistant), or `both`. |
| `microphone` | - | A microphone source recorded with the screencast. |
| `sound` | `true` | Record what the device plays. |
| `relay` | `false` | Allow captures to the relay link (esphome-relay-link). |
| `on_screenshot` / `on_screencast_started` / `on_screencast_stopped` | - | Events. |

```yaml
screen_capture:
  screenshot_directory: /sdcard/screenshots
  screencast_directory: /sdcard/screencasts

button:
  - platform: template
    name: Screenshot
    on_press:
      - screen_capture.screenshot:
```

Actions: `screen_capture.screenshot`, `screencast_start`, `screencast_stop`, `screencast_toggle`, `state_read`
(`on_read`). Conditions: `screen_capture.is_running`, `is_casting`, `has_microphone`.

## `stream_receiver`

A media player that shows a stream sent by Home Assistant (a remote desktop or browser rendered there): screen
rectangles into an LVGL canvas, sound to a speaker, touches back to the sender, AVI streams through an `avi`
player.

| Option | Default | Description |
|---|---|---|
| `port` | required | TCP port the sender connects to. |
| `lvgl_id` | required | The LVGL instance with the `video_output`. |
| `canvas_id` | - | The LVGL canvas the picture goes to, one of the `video_output` canvases with a width and height in pixels. |
| `speaker` | - | Sound output. A `resampler` needs the ESPHome core of esphome-package-manager (see esphome-audio). |
| `avi_player` | - | An `avi` media player for AVI streams. |
| `max_frame_size` | `128kB` | Largest update, 16 KB - 1 MB. |

In full screen (no `canvas_id`, or `fullscreen: true`) a sender's whole pictures are decoded straight into the display's
frame buffer, with LVGL paused while they show. That needs two frame buffers; otherwise, and for single rectangles, the
picture goes through the canvas.

Touches on the picture go back to the sender; they come from the touchscreen through `hid`. While a picture shows
straight in the frame buffer, keys, characters and the mouse go to a sender that asks for them. The sender's channel list
is in `relay_link` ([esphome-relay-link](https://github.com/p1ngb4ck/esphome-relay-link)):
`relay_link.channels.refresh`, `relay_link.channels.play` (`index`), `relay_link.channels.stop`.

Action: `media_player.stream.output` (`fullscreen`: true / false). Condition: `media_player.stream.is_playing`.

## `apps`

Apps that share the screen: starting one stops the ones it is interlocked with.

| Option | Default | Description |
|---|---|---|
| `id` | required | The app. |
| `interlock` | `[]` | Apps stopped when this one starts. |
| `on_start` / `on_stop` | - | What starting / stopping does (open the page, start the player, ...). |

```yaml
apps:
  - id: video_app
    interlock: [camera_app, games_app]
    on_start:
      - lvgl.page.show: video_page
  - id: camera_app
    interlock: [video_app, games_app]
  - id: games_app
    interlock: [video_app, camera_app]
```

Actions `apps.start` / `apps.stop` (the app ID), condition `apps.is_running`.

## Media player options

Every media player (`speaker`, `avi`, `usb_audio`, ...) can take these blocks. Each block is a component of its own that
`media_player` loads: `media_player_pictures`, `media_player_controls`, `media_player_queue`,
`media_player_extended_api`. List the ones you use in `external_components`. Instead of a block in the player, a
component can also stand on its own with `media_player_id`:

```yaml
media_player_queue:
  - media_player_id: music
    max_entries: 1000
```

### `pictures`

Component `media_player_pictures`: pictures and slideshows in an `online_image`.

| Option | Default | Description |
|---|---|---|
| `image_id` | required | The `online_image` that shows the picture. |
| `directories` | `[]` | Storage folders offered as picture sources. |
| `slideshow_interval` | `5s` | Time per picture. |
| `default_image_index` | `0` | Picture shown first, or `off`. |
| `thumbnails` | `[]` | Up to 50 `online_image`s for thumbnails. |
| `on_picture` | - | A picture is shown. |

Actions: `media_player.pictures.show` (`index` or `path`), `open_directory` (`directory`), `set_interval` (`interval`),
`thumbnail_show` (`slot`), `next`, `previous`, `slideshow_start`, `slideshow_stop`, `slideshow_toggle`,
`thumbnails_next`, `thumbnails_previous`, `close`.

### `controls`

Component `media_player_controls`: an on-screen control bar (LVGL) over the video. On its own it also takes
`pictures_id` and `queue_id`.

| Option | Default | Description |
|---|---|---|
| `lvgl_id` | the only one | The LVGL instance. |
| `buttons` | `[previous, play_pause, stop, next]` | From `previous`, `rewind`, `play_pause`, `forward`, `next`, `repeat`, `volume_down`, `volume_up`, `stop`, `exit`, `fullscreen`. |
| `hide_after` | `5s` | Hide the bar after this long without input. |
| `title` | `true` | Show the title. |
| `seek` | `true` | Show the seek bar. |
| `bar_style_id`, `button_style_id`, `accent_button_style_id`, `focus_style_id`, `seek_style_id`, `seek_indicator_style_id` | - | LVGL styles for theming. |
| `on_exit` / `on_fullscreen` | - | The `exit` / `fullscreen` button. |
| `on_channel_up` / `on_channel_down` | - | The channel keys. |

Actions: `media_player.controls.show`, `hide`, `toggle`, `set_title` (`title`).

### `queue`

Component `media_player_queue`: a play queue.

| Option | Default | Description |
|---|---|---|
| `max_entries` | `500` | 1-5000. |
| `relay` | `false` | Items from Home Assistant through the relay link. |

Actions: `media_player.queue.add` (`path`, `title`), `play` (`index`), `play_or_resume`, `next`, `previous`, `stop`,
`clear`, `set_shuffle` (`shuffle`), `set_repeat` (`repeat`: `off`, `one`, `all`).

### `extended_api_services`

Component `media_player_extended_api`: API actions for Home Assistant (play with metadata, commands, volume, cover art)
and a status text sensor. It needs the command registry in the ESPHome core of
[esphome-package-manager](https://github.com/p1ngb4ck/esphome-package-manager), so it works in
[p1ngb4ck/esphome](https://github.com/p1ngb4ck/esphome) `dev`, not through `external_components` on a stock ESPHome.

| Option | Default | Description |
|---|---|---|
| `status` | `{name: Media status}` | Text sensor with the player's status. |
| `cover_canvases` | - | 1-3 LVGL canvases that show the cover art (needs `lvgl_id`). |
| `lvgl_id` | - | The LVGL instance. |

```yaml
media_player:
  - platform: speaker
    id: music
    extended_api_services: true
    queue:
      max_entries: 1000
```

## `online_image` from a path

`online_image` takes `url` or `path`: a file on a storage, read through the storage interface. Without both the source
is set later with `online_image.set_url`. `http_request` is loaded only with `url`. With `format: AUTO` the format
follows the file extension of a path and the server's content type of a URL.

```yaml
online_image:
  - id: picture
    path: /sdcard/pictures/start.jpg
    format: JPEG
    type: RGB565
```

## `file` image platform

ESPHome's `image: platform: file` with one more option. This `file` holds only the image platform; ESPHome's own
`file:` block (files on a filesystem) is not in it.

| Option | Default | Description |
|---|---|---|
| `packed` | `false` | ESP32: the picture is compressed in flash and unpacked into RAM while it is used. |

```yaml
image:
  - platform: file
    id: background
    file: images/background.png
    type: RGB565
    packed: true
```
