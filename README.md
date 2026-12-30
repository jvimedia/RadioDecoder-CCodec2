# CCodec2

codec2's OFDM data modems (DATAC0, 1, 3, 4, 13, 14) packaged as a Swift package that builds a
dynamic library, `CCodec2.framework`. The RadioDecoder app uses it for its "Codec2 Data" mode.

Licence: GNU LGPL 2.1, see `COPYING`.

* `Sources/CCodec2/codec2/`: unmodified files from [codec2](https://github.com/drowe67/codec2),
  commit `e7795cfa61346ef3cd5635d55562f818bb288fc6`, © David Rowe and contributors. Only the subset
  the data modes need. `codec2/version.h` is generated (codec2's CMake normally writes it).
* `Sources/CCodec2/rk_codec2.c`, `include/rk_codec2.h`: a thin wrapper around `freedv_api.h`,
  under the same licence.

## Build

    xcodebuild -scheme CCodec2 -destination 'generic/platform=macOS' -configuration Release -derivedDataPath build build
    xcodebuild -scheme CCodec2 -destination 'generic/platform=iOS' -configuration Release -derivedDataPath build build

The framework is then in `build/Build/Products/Release/PackageFrameworks/` (Mac) or
`build/Build/Products/Release-iphoneos/PackageFrameworks/` (iOS).

## Use a modified version with RadioDecoder

Keep the functions in `rk_codec2.h`, build the framework and put it in place of the app's copy:

* Mac: `RadioDecoder.app/Contents/Frameworks/CCodec2.framework`
* iOS: `RadioDecoder.app/Frameworks/CCodec2.framework`

Then sign the framework and the app again. On the Mac an ad-hoc signature is enough:

    codesign --force --sign - RadioDecoder.app/Contents/Frameworks/CCodec2.framework
    codesign --force --sign - RadioDecoder.app

On iOS sign both with your own development certificate and profile.
