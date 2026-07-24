# YouTube Downloader

A small C++ console app that downloads videos from YouTube as either:

- MP4 with merged audio
- MP3 audio only

The app saves downloads into a `Youtube` folder in the project directory.

## Features

- Prompt for a YouTube URL
- Choose between:
  - `1. MP4 with merged audio`
  - `2. MP3`
- Uses `yt-dlp` for downloading
- Uses `ffmpeg` for MP4 audio/video merging

## Requirements

Before running the app, install these tools and make sure they are available in your `PATH`:

1. `yt-dlp`
2. `ffmpeg`

### Windows install example

```powershell
pip install yt-dlp
winget install --id Gyan.FFmpeg --accept-source-agreements --accept-package-agreements
```

## Build

From the project folder:

```powershell
g++ main.cpp -o main
```

## Run

```powershell
./main
```

## Usage

When the app starts:

1. Choose `1` for MP4 with merged audio, or `2` for MP3.
2. Enter the YouTube video link.
3. The download will be saved inside the `Youtube` folder.

## Notes

- MP4 with merged audio requires `ffmpeg`.
- Without `ffmpeg`, yt-dlp can download the streams separately, but it cannot combine them into a single playable MP4 with audio.
- The output filename will use the video title automatically.

## Project files

- `main.cpp` — C++ downloader logic
- `README.md` — project documentation