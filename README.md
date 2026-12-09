# Windows: devicePixelRatio not updated after a DPI change with no resize

Minimal Flutter Windows app reproducing a stale `devicePixelRatio`: a frameless window moved to exactly cover a monitor with a different DPI keeps the old monitor's ratio.

## Requirements

Two monitors with different scale factors, for example 125% and 100%.

## Run

```console
flutter run -d windows
```

The app prints `devicePixelRatio=... logicalSize=...` on every build and shows the same values on screen. The window moves itself to a monitor whose DPI differs from the one it was created on.

- Actual: the old monitor's ratio, e.g. `devicePixelRatio=1.25 logicalSize=Size(2048.0, 576.0)` on a 2560×720 monitor at 100%.
- Expected: `devicePixelRatio=1.0 logicalSize=Size(2560.0, 720.0)`.

The repro is two runner changes on top of `flutter create`; see the last commit. Both are needed:

1. `WM_NCCALCSIZE` returns 0, so the client area is the whole window (frameless).
2. Before the first frame, `SetWindowPos` makes the window exactly cover the other monitor.

`workaround.patch` resends the client size to the Flutter view from `WM_DPICHANGED`, which fixes it.
