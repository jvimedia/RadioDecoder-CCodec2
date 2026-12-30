// swift-tools-version:5.9
import PackageDescription

// codec2's OFDM data modems as a dynamic library (LGPL 2.1, see README.md and COPYING).
// Dynamic on purpose: the app loads it as CCodec2.framework, so it can be replaced.
let package = Package(
    name: "CCodec2",
    platforms: [.macOS(.v14), .iOS(.v17)],
    products: [.library(name: "CCodec2", type: .dynamic, targets: ["CCodec2"])],
    targets: [
        .target(name: "CCodec2", cSettings: [
            .headerSearchPath("codec2"),
            .define("FREEDV_MODE_EN_DEFAULT", to: "0"), .define("CODEC2_MODE_EN_DEFAULT", to: "0"),
            .define("FREEDV_MODE_DATAC0_EN", to: "1"), .define("FREEDV_MODE_DATAC1_EN", to: "1"),
            .define("FREEDV_MODE_DATAC3_EN", to: "1"), .define("FREEDV_MODE_DATAC4_EN", to: "1"),
            .define("FREEDV_MODE_DATAC13_EN", to: "1"), .define("FREEDV_MODE_DATAC14_EN", to: "1"),
            .define("GIT_HASH", to: "\"e7795cfa\""),
        ]),
    ]
)
