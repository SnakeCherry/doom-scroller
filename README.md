# doom-scroller

Le Doom-Scroller tracks your head using your right eye as a reference point. Move head up, scroll up, move head down, scroll down.

So you can watch reels or read articles on your computer without moving a finger

## Choose a mode

- `./run.sh` sends wheel events to the page under the pointer. The preview shows the requested direction. Hold your head about 5% of your face height above or below neutral to scroll. When the preview says “Hold centre”, pause at neutral for 0.2 seconds before starting another movement. This prevents a brief overshoot from reversing the scroll. Press R in the preview to recalibrate.
- `./run.sh --feeds` sends individual arrow keys to supported Brave tabs on macOS. Bring the feed to the front after launching. Return to centre between gestures.

On macOS, grant Accessibility access to the launching app or executable if prompted, then restart it. Camera permission alone is insufficient for scrolling.

## Build

Use a C++17 compiler, CMake 3.16 or newer, and OpenCV 4 with desktop HighGUI, video capture, DNN, object detection and the contrib face and tracking modules. The build was tested on macOS with Apple Clang and OpenCV 4.13. Linux needs X11 and Xtst development libraries. The Linux and Windows scroll backends are untested here.

On macOS with Homebrew, install the Xcode command line tools and run

```sh
brew install cmake opencv
./build.sh -DOpenCV_DIR="$(brew --prefix opencv)/lib/cmake/opencv4"
```

If CMake already finds OpenCV, run `./build.sh` without arguments. The equivalent commands for a single-configuration generator are

```sh
cmake -S . -B out/build -DCMAKE_BUILD_TYPE=Debug
cmake --build out/build --parallel
```

Python and Conan are optional for this workflow. You can compile without either model.

## Supply the models

Create a `models` directory in the project root. Supply actual ONNX files from sources you trust and check their terms of use. Weights are excluded from the source distribution.

| File under models/ | Purpose |
| --- | --- |
| `face_detection_yunet_2023mar.onnx` | [OpenCV Zoo YuNet](https://github.com/opencv/opencv_zoo/tree/main/models/face_detection_yunet) detector |
| `webface_r50_pfc.onnx` | ArcFace R50 recognition network accepting 112 × 112 RGB faces and producing 512 features |

The original distribution source for the recognition weights has not been verified. The SHA-256 hashes of the files used for the synthetic test are

```text
8f2383e4dd3cfbb4553ea8718107fc0423210dc964f9f4280604804ed2552fa4  face_detection_yunet_2023mar.onnx
de0941494edf843c5605758cc76b104f4871c2e83fd6051fd1c7d077d659cdac  webface_r50_pfc.onnx
```

After adding both files, rerun `./build.sh` to register the optional test. Run `(cd out/build && ctest --output-on-failure)` to check detection on a blank image and matching on synthetic pixels. This test opens no camera or window and sends no scroll events.

## Head Feeds for macOS

Head Feeds uses vertical head movements to navigate Instagram Reels and TikTok in Brave Browser. It builds from this repository’s YuNet, webcam and logger code. It needs the OpenCV installation described above and **only the YuNet model** in the root `models/` folder. ArcFace and the main EYE executable are unnecessary for this mode.

From the repository root, run

```sh
./head-feeds/build.sh
```

This builds `out/build/EYE-feed` and runs a camera-free test of the detector, gesture sequence and URL checks. The script accepts CMake options such as `-DOpenCV_DIR=...`. The regular macOS build also builds this target.

Double-click [Open Reels.command](head-feeds/Open%20Reels.command) or [Open TikTok.command](head-feeds/Open%20TikTok.command) in Finder. To use an already open feed, run `./out/build/EYE-feed --watch` from the repository root. Allow Camera, Accessibility and Automation access to Brave when prompted. Keep Brave in front and avoid focusing text fields.

1. Face the camera alone and hold still until the terminal prints “Ready”.
2. Move your head down or up by a little over one tenth of your face height and hold briefly. The tracker sends one Down or Up arrow.
3. Return to centre before repeating. If detection is lost for more than 0.45 seconds or multiple faces appear, hold still to recalibrate.
4. Press **Ctrl-C** in the tracker terminal to stop. Changing tabs or switching apps leaves the camera running.

For each gesture with Brave in front, the tracker reads the active tab URL locally using AppleScript. It sends arrow keys only on Instagram Reel pages or supported TikTok pages (home, For You, Following and individual videos). It does not save URLs, frames or face embeddings. The sites themselves still receive normal browser traffic.

Technically, integrated with [Yo-Chat](https://github.com/SnakeCherry/Yo-Chat), for the reels and tiktok command but exists here standalone too.

## Run the main tracker

From the project root, run `./run.sh` or launch the built EYE executable with the project root as its working directory. On macOS, allow camera access and, if needed for scrolling, Accessibility access for the launching app. The default camera is device 0.

1. Sit in a neutral position. A single visible face is selected automatically. If there are several, click your face in the preview.
2. Place the pointer over a scrollable test document. Move your head slightly up or down. Return to the starting height to stop.
3. Focus the preview for keyboard controls.

| Key | Action |
| --- | --- |
| R | Select again and reset the neutral height |
| L | Toggle matching every tenth frame to reduce CPU use |
| M | Shrink the preview to 300 × 150 while tracking continues |
| Esc | Quit |

Scroll events can affect other applications. Matching chooses the highest positive similarity and can switch to the wrong person. Use a single-person setting and keep the preview accessible. This prototype is unsuitable for identity verification.

## Privacy

The app processes frames locally and holds the selected face representation in memory. It does not record video, save embeddings or write tracking logs by default. Only use the camera with everyone’s consent.


Barely any git history since I was silly and had personal history in my dev repo, so ported over to new clean repo.
