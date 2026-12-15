// SnapBeauty iOS SDK public interface (Objective-C; imported as Swift module `SnapBeauty`).
// Not thread-safe: use one engine from one queue.
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <CoreVideo/CoreVideo.h>
#import <Metal/Metal.h>

// Public symbols stay visible when the library is built with -fvisibility=hidden
// (macOS dylib and iOS single-object prelinked static archive).
#if defined(__APPLE__)
#define SNAPBEAUTY_PUBLIC __attribute__((visibility("default")))
#else
#define SNAPBEAUTY_PUBLIC
#endif

NS_ASSUME_NONNULL_BEGIN

FOUNDATION_EXPORT SNAPBEAUTY_PUBLIC NSErrorDomain const SnapBeautyErrorDomain;
/// Native engine status codes (xm_status), separate from LicenseStatus.code.
FOUNDATION_EXPORT SNAPBEAUTY_PUBLIC NSErrorDomain const SnapBeautyEngineErrorDomain;

typedef NS_ENUM(NSInteger, SnapBeautyLicenseCode) {
    SnapBeautyLicenseValid=0, SnapBeautyLicenseGrace, SnapBeautyLicenseMissing,
    SnapBeautyLicenseMalformed, SnapBeautyLicenseUnknownKey, SnapBeautyLicenseBadSignature,
    SnapBeautyLicenseAppMismatch, SnapBeautyLicenseNotYetValid, SnapBeautyLicenseExpired,
    SnapBeautyLicenseClockRollback, SnapBeautyLicenseVersionMismatch, SnapBeautyLicenseLeaseRequired,
    SnapBeautyLicenseStorageError, SnapBeautyLicenseIdentityError,
    SnapBeautyLicenseCertificateInvalid, SnapBeautyLicenseLeaseInvalid, SnapBeautyLicenseLeaseExpired,
    SnapBeautyLicenseOfflineGrace, SnapBeautyLicenseRevoked, SnapBeautyLicenseCacheRollback
};

NS_SWIFT_NAME(LicenseStatus)
SNAPBEAUTY_PUBLIC @interface SnapBeautyLicenseStatus : NSObject
@property (nonatomic, readonly) SnapBeautyLicenseCode code;
@property (nonatomic, readonly) int64_t expiresAt; // Unix seconds
@property (nonatomic, readonly) uint32_t featureBits; // beauty_basic=1, makeup=2, multiface=4, background=8, sticker=16, gesture=32, avatar=64, beauty_shape=128, beauty_pro=256, filter=512
@property (nonatomic, readonly, copy) NSSet<NSString *> *features;
@property (nonatomic, readonly, copy) NSString *licenseId;
@property (nonatomic, readonly) int64_t revision;
@property (nonatomic, readonly, copy) NSString *network;
@property (nonatomic, readonly) BOOL usable;
- (instancetype)init NS_UNAVAILABLE;
@end

/// Process-wide offline authorization. Call before constructing engines; call again to renew.
/// The License identity is the main bundle identifier (`CFBundleIdentifier`), with platform `ios` on iOS and
/// `macos` on macOS. A host without a bundle identifier (e.g. a bare command-line tool) cannot be
/// licensed: with a License present the status code is `SnapBeautyLicenseIdentityError`. Package such
/// a host as an app bundle.
SNAPBEAUTY_PUBLIC @interface SnapBeauty : NSObject
+ (SnapBeautyLicenseStatus *)initializeWithLicense:(NSString *)license NS_SWIFT_NAME(initialize(license:));
+ (SnapBeautyLicenseStatus *)licenseStatus;
/// Main-queue callback once per authorization error transition; nil removes it.
/// Unusable authorization leaves input pixels unchanged and applies no effects.
+ (void)setLicenseErrorHandler:(nullable void (^)(SnapBeautyLicenseStatus *status))handler NS_SWIFT_NAME(setLicenseErrorHandler(_:));
/// Renews now (e.g. network restored / foreground), skipping failure backoff. Never blocks.
+ (void)refreshLeaseAsync;
+ (void)refreshLicenseAsync;
@end

/// Skin parameters. 0 turns an effect off; `smoothing` ranges 0-6, the others 0-1.
NS_SWIFT_NAME(SkinParams)
SNAPBEAUTY_PUBLIC @interface SnapBeautySkinParams : NSObject <NSCopying>
@property (nonatomic) float smoothing; // 磨皮，0–6
@property (nonatomic) float brightening; // 美白
@property (nonatomic) float rosiness; // 红润
@property (nonatomic) float sharpness; // 锐化
@property (nonatomic) float texture; // 清晰
@property (nonatomic) float blemishRemoval; // 祛斑痘
@property (nonatomic) float eyeBrightening; // 亮眼
@property (nonatomic) float teethWhitening; // 美牙
@property (nonatomic) float undereyeBags; // 去黑眼圈
@property (nonatomic) float smileLines; // 去法令纹
@property (nonatomic) float faceContour; // 五官立体
@property (nonatomic) float aegyoSal; // 眼妆（含卧蚕提亮与下沿阴影）
@end

/// Face shape parameters, 0-1. Bidirectional ones are neutral at 0.5, the rest at 0.
NS_SWIFT_NAME(FaceParams)
SNAPBEAUTY_PUBLIC @interface SnapBeautyFaceParams : NSObject <NSCopying>
@property (nonatomic) float faceSlimming; // neutral 0
@property (nonatomic) float faceVTaper; // neutral 0
@property (nonatomic) float faceNarrowing; // neutral 0
@property (nonatomic) float faceShortening; // neutral 0
@property (nonatomic) float faceShrinking; // neutral 0
@property (nonatomic) float cheekboneWidth; // neutral 0
@property (nonatomic) float jawWidth; // neutral 0
@property (nonatomic) float eyeScale; // neutral 0
@property (nonatomic) float eyeRoundness; // neutral 0
@property (nonatomic) float chinLength; // neutral 0.5
@property (nonatomic) float foreheadHeight; // neutral 0.5
@property (nonatomic) float noseWidth; // neutral 0
@property (nonatomic) float mouthSize; // neutral 0.5
@property (nonatomic) float lipFullness; // neutral 0.5
@property (nonatomic) float eyePosition; // neutral 0.5
@property (nonatomic) float eyeCornerOpening; // neutral 0
@property (nonatomic) float eyelidFold; // neutral 0
@property (nonatomic) float eyeDistance; // neutral 0.5
@property (nonatomic) float eyeTilt; // neutral 0.5
@property (nonatomic) float noseLength; // neutral 0.5
@property (nonatomic) float philtrumLength; // neutral 0.5
@property (nonatomic) float mouthCorners; // neutral 0
@property (nonatomic) float browPosition; // neutral 0.5
@property (nonatomic) float browDistance; // neutral 0.5
@property (nonatomic) float browThickness; // neutral 0.5
@end

/// Studio lighting and split-tone foreground/background grading parameters.
/// Shares the portrait segmentation mask (Vision ANE or TFLite); all zeros disable (zero overhead).
NS_SWIFT_NAME(StudioLightingParams)
SNAPBEAUTY_PUBLIC @interface SnapBeautyStudioLightingParams : NSObject <NSCopying>
@property (nonatomic) float bgDim;         // 0-1: background dimming
@property (nonatomic) float bgDesaturate;  // 0-1: background desaturation (1 = monochrome)
@property (nonatomic) float bgWarmth;      // -1-1: negative cool cyan, positive warm amber
@property (nonatomic) float fgLift;        // 0-1: portrait key fill-light lift
@property (nonatomic) float rimLight;      // 0-1: directional hair/shoulder rim light
@property (nonatomic) float rimAngleDeg;   // light source angle in degrees (default 35)
@property (nonatomic) float rimColorR;     // 0-1 (default 1.0)
@property (nonatomic) float rimColorG;     // 0-1 (default 0.90)
@property (nonatomic) float rimColorB;     // 0-1 (default 0.76)
+ (instancetype)off;
+ (instancetype)studioKey;
+ (instancetype)cinematicCool;
+ (instancetype)colorPop;
@end

/// Real-time GPU chroma key (green/blue screen) parameters.
/// Zero model dependency (<0.5 ms GPU); works with Blur, Image, or dynamic Texture/PixelBuffer
/// virtual backgrounds and StudioLighting, or outputs transparent cutout alpha when no background is set.
NS_SWIFT_NAME(ChromaKeyParams)
SNAPBEAUTY_PUBLIC @interface SnapBeautyChromaKeyParams : NSObject <NSCopying>
@property (nonatomic) BOOL enabled;
@property (nonatomic) float keyColorR;   // 0-1 (default 0.0)
@property (nonatomic) float keyColorG;   // 0-1 (default 1.0)
@property (nonatomic) float keyColorB;   // 0-1 (default 0.0)
@property (nonatomic) float similarity;  // 0-1 (default 0.40)
@property (nonatomic) float smoothness;  // 0-1 (default 0.10)
@property (nonatomic) float spill;       // 0-1 (default 0.35)
+ (instancetype)off;
+ (instancetype)greenScreen;
+ (instancetype)blueScreen;
@end

/// Model-free real-time GPU low-light video enhancement parameters (Retinex shadow lift + 16-bit EMA auto-metering
/// + spatial/temporal denoise + exposure/temperature). Runs before face tracking and beauty; default OFF (zero overhead).
NS_SWIFT_NAME(LowLightParams)
SNAPBEAUTY_PUBLIC @interface SnapBeautyLowLightParams : NSObject <NSCopying>
@property (nonatomic) BOOL enabled;
@property (nonatomic) float strength;
@property (nonatomic) BOOL autoAdapt;
@property (nonatomic) float denoise;
@property (nonatomic) float exposure;
@property (nonatomic) float temperature;
+ (instancetype)off;
+ (instancetype)autoEnhance NS_SWIFT_NAME(auto);
+ (instancetype)night;
+ (instancetype)backlit;
@end

/// Unified Douyin-style eye makeup parameters bundling eyeshadow, aegyo-sal (卧蚕), and procedural GPU natural contact lens (自然美瞳).
/// Default OFF (zero overhead). Overrides only the eye layer of any active whole-face style, independent of `makeup` strength.
NS_SWIFT_NAME(EyeMakeupParams)
SNAPBEAUTY_PUBLIC @interface SnapBeautyEyeMakeupParams : NSObject <NSCopying>
/// Preset ("daily"/"sweet"/"smoky"/"glam"/"cool"/"forest") or numeric eyeshadow id "1".."22", or nil/empty for lens-only.
@property (nonatomic, copy, nullable) NSString *styleId NS_SWIFT_NAME(id);
/// Master strength in [0, 1]; 0 turns eye makeup off.
@property (nonatomic) float strength;
/// Relative eyeshadow multiplier in [0, 1] (default 1.0).
@property (nonatomic) float eyeshadowScale;
/// Relative aegyo-sal multiplier in [0, 1] (default 1.0); combined via max with `skin.aegyoSal`.
@property (nonatomic) float aegyoSalScale;
/// Natural contact lens shade: nil/empty follows preset, @"none" disables lens, or
/// @"amber_brown" / @"milk_tea" / @"mist_gray" / @"hazel_gold" / @"ocean_blue" / @"olive_green".
@property (nonatomic, copy, nullable) NSString *contactLensId;
/// Relative natural contact lens multiplier in [0, 1] (default 1.0).
@property (nonatomic) float contactLensScale;
+ (instancetype)off;
+ (instancetype)daily;
+ (instancetype)sweet;
+ (instancetype)smoky;
+ (instancetype)glam;
+ (instancetype)cool;
+ (instancetype)forest;
+ (instancetype)contactLensOnly:(NSString *)lensId strength:(float)strength NS_SWIFT_NAME(contactLensOnly(_:strength:));
@end

typedef NS_ENUM(NSInteger, SnapBeautyPixelFormat) {
    SnapBeautyPixelFormatRGBA8 NS_SWIFT_NAME(rgba8) = 0,
    SnapBeautyPixelFormatBGRA8 NS_SWIFT_NAME(bgra8) = 1,
    SnapBeautyPixelFormatNV12  NS_SWIFT_NAME(nv12)  = 2,
    SnapBeautyPixelFormatNV21  NS_SWIFT_NAME(nv21)  = 3,
    SnapBeautyPixelFormatI420  NS_SWIFT_NAME(i420)  = 4,
} NS_SWIFT_NAME(PixelFormat);

/// Immutable caller-owned YUV 4:2:0 snapshot (NV12 / NV21 / I420), tightly packed (`width * height * 3 / 2` bytes).
NS_SWIFT_NAME(YuvFrame)
SNAPBEAUTY_PUBLIC @interface SnapBeautyYuvFrame : NSObject
@property (nonatomic, readonly) NSInteger width;
@property (nonatomic, readonly) NSInteger height;
@property (nonatomic, readonly) SnapBeautyPixelFormat format;
@property (nonatomic, readonly, copy) NSData *data;
- (instancetype)init NS_UNAVAILABLE;
@end

/// Immutable caller-owned snapshot. RGBA8, tightly packed, row zero is the image top.
NS_SWIFT_NAME(RgbaImage)
SNAPBEAUTY_PUBLIC @interface SnapBeautyRgbaImage : NSObject
@property (nonatomic, readonly) NSInteger width;
@property (nonatomic, readonly) NSInteger height;
@property (nonatomic, readonly, copy) NSData *data;
- (instancetype)init NS_UNAVAILABLE;
@end

/// Sanitized per-face semantic anchors, head pose, and interaction states.
/// All coordinates are normalized [0, 1] in upright frame space (top-left origin); Euler angles are in degrees.
/// Never exposes raw internal 468 landmarks.
NS_SWIFT_NAME(FaceAnchor)
SNAPBEAUTY_PUBLIC @interface SnapBeautyFaceAnchor : NSObject
@property (nonatomic, readonly) NSInteger faceId;
@property (nonatomic, readonly) CGRect rect;
@property (nonatomic, readonly) CGPoint foreheadTop;
@property (nonatomic, readonly) CGPoint browCenter;
@property (nonatomic, readonly) CGPoint leftEye;
@property (nonatomic, readonly) CGPoint rightEye;
@property (nonatomic, readonly) CGPoint eyesCenter;
@property (nonatomic, readonly) CGPoint noseTip;
@property (nonatomic, readonly) CGPoint mouthCenter;
@property (nonatomic, readonly) CGPoint chin;
@property (nonatomic, readonly) CGPoint leftCheek;
@property (nonatomic, readonly) CGPoint rightCheek;
@property (nonatomic, readonly) float yaw;
@property (nonatomic, readonly) float pitch;
@property (nonatomic, readonly) float roll;
@property (nonatomic, readonly) BOOL mouthOpen;
@property (nonatomic, readonly) BOOL eyeBlink;
@property (nonatomic, readonly) BOOL headNod;
- (instancetype)init NS_UNAVAILABLE;
@end

typedef NS_ENUM(NSInteger, SnapBeautyHandGesture) {
    SnapBeautyHandGestureNone NS_SWIFT_NAME(none) = 0,
    SnapBeautyHandGestureFingerHeart NS_SWIFT_NAME(fingerHeart) = 1,
    SnapBeautyHandGestureTwoHandHeart NS_SWIFT_NAME(twoHandHeart) = 2,
    SnapBeautyHandGestureVictory NS_SWIFT_NAME(victory) = 3,
    SnapBeautyHandGestureThumbsUp NS_SWIFT_NAME(thumbsUp) = 4,
    SnapBeautyHandGestureOk NS_SWIFT_NAME(ok) = 5,
    SnapBeautyHandGestureOpenPalm NS_SWIFT_NAME(openPalm) = 6,
    SnapBeautyHandGestureFist NS_SWIFT_NAME(fist) = 7,
    SnapBeautyHandGesturePointUp NS_SWIFT_NAME(pointUp) = 8,
    SnapBeautyHandGestureLoveYou NS_SWIFT_NAME(loveYou) = 9,
    SnapBeautyHandGestureSixSixSix NS_SWIFT_NAME(sixSixSix) = 10,
    SnapBeautyHandGesturePistol NS_SWIFT_NAME(pistol) = 11,
    SnapBeautyHandGestureFistPalm NS_SWIFT_NAME(fistPalm) = 12,
    SnapBeautyHandGestureNamaste NS_SWIFT_NAME(namaste) = 13,
} NS_SWIFT_NAME(HandGesture);

typedef NS_ENUM(NSInteger, SnapBeautyHandedness) {
    SnapBeautyHandednessUnknown NS_SWIFT_NAME(unknown) = 0,
    SnapBeautyHandednessLeft NS_SWIFT_NAME(left) = 1,
    SnapBeautyHandednessRight NS_SWIFT_NAME(right) = 2,
} NS_SWIFT_NAME(Handedness);

/// Sanitized per-hand semantic anchors and debounced gesture state.
/// All coordinates are normalized [0, 1] in upright frame space (top-left origin).
/// Never exposes raw internal 21 hand landmarks.
NS_SWIFT_NAME(HandAnchor)
SNAPBEAUTY_PUBLIC @interface SnapBeautyHandAnchor : NSObject
@property (nonatomic, readonly) NSInteger handId;
@property (nonatomic, readonly) SnapBeautyHandedness handedness;
@property (nonatomic, readonly) float score;
@property (nonatomic, readonly) CGRect rect;
@property (nonatomic, readonly) CGPoint wrist;
@property (nonatomic, readonly) CGPoint palmCenter;
@property (nonatomic, readonly) CGPoint thumbTip;
@property (nonatomic, readonly) CGPoint indexTip;
@property (nonatomic, readonly) CGPoint heartCenter;
@property (nonatomic, readonly) SnapBeautyHandGesture gesture;
@property (nonatomic, readonly) float gestureConfidence;
- (instancetype)init NS_UNAVAILABLE;
@end

/// Rendering mode for built-in cross-platform 3D glTF/VRM avatar rendering.
typedef NS_ENUM(NSInteger, SnapBeautyAvatarMode) {
    SnapBeautyAvatarModeOff NS_SWIFT_NAME(off) = 0,
    SnapBeautyAvatarModeReplaceBg NS_SWIFT_NAME(replaceBg) = 1,
    SnapBeautyAvatarModeHeadOverlay NS_SWIFT_NAME(headOverlay) = 2,
} NS_SWIFT_NAME(AvatarMode);

/// 52-dimensional MediaPipe/ARKit-compatible facial blendshape weights and 6DoF rigid head pose
/// for driving 3D avatars.
NS_SWIFT_NAME(FaceBlendshape)
SNAPBEAUTY_PUBLIC @interface SnapBeautyFaceBlendshape : NSObject
@property (nonatomic, readonly) NSInteger faceId;
@property (nonatomic, readonly) float confidence;
/// 52 coefficients in [0, 1]; index 0 is `_neutral`.
@property (nonatomic, readonly, copy) NSArray<NSNumber *> *blendshapes;
/// Column-major 4x4 right-handed head transform matrix (16 floats).
@property (nonatomic, readonly, copy) NSArray<NSNumber *> *headMatrix;
@property (nonatomic, readonly) float yaw;
@property (nonatomic, readonly) float pitch;
@property (nonatomic, readonly) float roll;
@property (nonatomic, readonly) float tx;
@property (nonatomic, readonly) float ty;
@property (nonatomic, readonly) float tz;
+ (NSArray<NSString *> *)blendshapeNames;
- (float)weightForName:(NSString *)name NS_SWIFT_NAME(weight(for:));
- (instancetype)init NS_UNAVAILABLE;
@end

typedef NS_ENUM(NSInteger, SnapBeautyInferenceBackend) {
    /// Default: automatically uses Metal GPU when the optional `SnapBeautyGPU` dependency is linked,
    /// and uses XNNPACK CPU otherwise.
    SnapBeautyInferenceBackendAuto NS_SWIFT_NAME(auto) = 0,
    /// Forces XNNPACK CPU inference even when `SnapBeautyGPU` is linked.
    SnapBeautyInferenceBackendCPU NS_SWIFT_NAME(cpu) = 1,
    /// Requests Metal GPU inference; falls back to XNNPACK CPU if `SnapBeautyGPU` is absent or unsupported.
    SnapBeautyInferenceBackendGPU NS_SWIFT_NAME(gpu) = 2,
} NS_SWIFT_NAME(InferenceBackend);

NS_SWIFT_NAME(SnapBeautyEngine)
SNAPBEAUTY_PUBLIC @interface SnapBeautyEngine : NSObject

/// SDK version, e.g. "1.0.0". In Swift call `SnapBeautyEngine.version()` (NSObject's class method `version`
/// shadows the property name there).
@property (class, nonatomic, readonly) NSString *version;
/// YES when the optional `SnapBeautyGPU` dependency is linked into the host process and a Metal device is available.
@property (class, nonatomic, readonly) BOOL isGpuInferenceAvailable;
+ (BOOL)isSupported;

/// Number of faces found in the last processed frame.
@property (nonatomic, readonly) NSInteger faceCount;
@property (nonatomic, readonly) BOOL faceDetected;
@property (nonatomic, readonly, copy) NSString *detectDelegate;
/// Preferred face-landmark inference backend (default `SnapBeautyInferenceBackendAuto`).
/// When the optional `SnapBeautyGPU` dependency is linked, `Auto` enables full-precision TFLite Metal GPU
/// inference automatically without code changes; omitting `SnapBeautyGPU` defaults to XNNPACK CPU.
/// Set `SnapBeautyInferenceBackendCPU` to force CPU even when `SnapBeautyGPU` is linked. Preserved across `close`.
@property (nonatomic) SnapBeautyInferenceBackend inferenceBackend;
/// Concrete landmark inference backend active in the live session (`GPU` or `CPU`; `CPU` before session creation).
@property (nonatomic, readonly) SnapBeautyInferenceBackend activeInferenceBackend;
/// YES when the semantic segmentation model is actively running on Metal GPU.
@property (nonatomic, readonly) BOOL segmentationGpuActive;
/// Last semantic segmentation inference duration in milliseconds (0 before first run).
@property (nonatomic, readonly) float lastSegmentationMs;
@property (nonatomic) BOOL debugLipFull;
@property (nonatomic) BOOL debugCaptureLipInput;

/// Maximum tracked faces, clamped to 1-4, default 1; requires multiface authorization.
/// Parameter setters take effect on the next frame.
@property (nonatomic) NSInteger maxFaces;
/// Adaptive frame cost budget in milliseconds, default 1000/30; 0 disables adaptation.
@property (nonatomic) float frameBudgetMs;
/// Face cap used for the last frame (at most maxFaces).
@property (nonatomic, readonly) NSInteger activeFaceLimit;
/// Last engine frame and tracking cost in milliseconds.
@property (nonatomic, readonly) float lastCostMs;
@property (nonatomic, readonly) float lastDetectMs;

/// Clears tracking and temporal smoothing. Serialize with process on the same queue.
- (void)resetSmoothing NS_SWIFT_NAME(resetSmoothing());
/// Stops the session and clears frame diagnostics; parameters are retained for reuse.
/// Objective-C uses close because NSObject's release is reserved by ARC.
- (void)close NS_SWIFT_NAME(release());
/// Original view and unusable authorization both preserve the input without effects or marks.
- (void)setShowOriginal:(BOOL)value;

/// The Metal device the engine renders with.
@property (nonatomic, readonly) id<MTLDevice> device;

/// Skin parameters; take effect on the next frame.
@property (nonatomic, copy) SnapBeautySkinParams *skin;

/// Face shape parameters; take effect on the next frame.
@property (nonatomic, copy) SnapBeautyFaceParams *face;

/// @param assetsPath  directory of the SDK's `Assets` folder (copied into the app bundle).
/// @param shadersPath directory of the SDK's `Shaders` folder (manifest.json + snapbeauty.metallib).
- (nullable instancetype)initWithAssetsPath:(NSString *)assetsPath
                                shadersPath:(NSString *)shadersPath
                                      error:(NSError **)error NS_DESIGNATED_INITIALIZER;

/// Convenience: `resourcesPath` contains both `Assets` and `Shaders` subfolders.
- (nullable instancetype)initWithResourcesPath:(NSString *)resourcesPath error:(NSError **)error;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/// Sets the filter; nil or @"origin" turns it off. `strength` is 0-1. A registered filter id works like a built-in one.
/// A numbered id that is neither built in nor registered fails the next frame instead of falling back to another variant.
- (void)setFilter:(nullable NSString *)filterId strength:(float)strength NS_SWIFT_NAME(setFilter(_:strength:));

/// Registers a filter LUT shipped by the host app so that `setFilter` can select it.
/// `png`: an 8-bit opaque PNG LUT, 256x16 (16^3 strip) or 512x512 (64^3 square), decoded exactly like the SDK's own LUTs.
/// `filterId`: 1-64 characters of [A-Za-z0-9_-], not @"origin", not a built-in filter and not registered before.
/// Lasts for this engine object (also after `close`). Thread-safe. The host is responsible for the LUT's license and attribution.
- (BOOL)registerFilter:(NSString *)filterId png:(NSData *)png error:(NSError **)error NS_SWIFT_NAME(registerFilter(_:png:));

/// Same as `registerFilter:png:error:` with an already decoded LUT: tightly packed opaque RGBA8, `width * height * 4` bytes.
- (BOOL)registerFilter:(NSString *)filterId rgba:(NSData *)rgba width:(NSInteger)width height:(NSInteger)height
                 error:(NSError **)error NS_SWIFT_NAME(registerFilter(_:rgba:width:height:));

/// Sets the makeup; nil removes it. `strength` is 0-1.
- (void)setMakeup:(nullable NSString *)makeupId strength:(float)strength NS_SWIFT_NAME(setMakeup(_:strength:));

/// Sets a standalone lipstick that replaces the current makeup's lip color (blush, eye shadow and brows stay)
/// and ignores the makeup strength. `rgba` holds 4 values in 0-1; A is the maximum opacity at `strength` 1.
/// nil turns it off and restores the makeup's own lip color. `strength` is 0-1. Invalid input (not 4 finite values,
/// or a non-finite strength) also turns it off.
- (void)setLipstick:(nullable NSArray<NSNumber *> *)rgba strength:(float)strength NS_SWIFT_NAME(setLipstick(_:strength:));

/// Sets standalone blush ("peach"/"rose"/"sunburn"/"tipsy"/"apricot"/"berry" or "1".."24").
/// Overrides only the blush layer of any active makeup style and ignores makeup strength.
/// Passing nil, empty string, or strength <= 0 turns it off and restores the style's own blush. Preserved across `close`.
- (void)setBlush:(nullable NSString *)blushId strength:(float)strength NS_SWIFT_NAME(setBlush(_:strength:));

/// Sets standalone eyebrow ("natural"/"soft"/"wild"/"arch"/"fine"/"bold" or "1".."19").
/// Overrides only the eyebrow layer of any active makeup style and ignores makeup strength.
/// Passing nil, empty string, or strength <= 0 turns it off and restores the style's own eyebrow. Preserved across `close`.
- (void)setEyebrow:(nullable NSString *)eyebrowId strength:(float)strength NS_SWIFT_NAME(setEyebrow(_:strength:));

/// Shorthand for unified Douyin-style eye makeup ("daily"/"sweet"/"smoky"/"glam"/"cool"/"forest" or "1".."22").
/// Passing nil, empty string, or strength <= 0 turns eye makeup off. Preserved across `close`.
- (void)setEyeMakeup:(nullable NSString *)eyeMakeupId strength:(float)strength NS_SWIFT_NAME(setEyeMakeup(_:strength:));

/// Detailed unified eye makeup controls (eyeshadow + aegyo-sal + procedural GPU natural contact lens); preserved across `close`.
@property (nonatomic, copy) SnapBeautyEyeMakeupParams *eyeMakeup;

/// Enables background blur virtual background; `strength` is 0-1 (0 turns virtual background off).
/// Takes effect on the next frame and is preserved across `close`. Requires the segmentation model asset.
- (void)setVirtualBackgroundBlur:(float)strength NS_SWIFT_NAME(setVirtualBackgroundBlur(_:));

/// Enables custom image virtual background from encoded image bytes (JPEG/PNG/WebP/HEIC).
/// The image is center-cropped to fill the frame. Passing nil clears the image background.
- (BOOL)setVirtualBackgroundImageData:(nullable NSData *)data error:(NSError **)error
    NS_SWIFT_NAME(setVirtualBackgroundImage(data:));

/// Enables custom image virtual background from tightly packed upright RGBA8 bytes (`width * height * 4`).
/// Passing nil clears the image background.
- (BOOL)setVirtualBackgroundImageRgba:(nullable NSData *)rgba width:(NSInteger)width height:(NSInteger)height
                                error:(NSError **)error
    NS_SWIFT_NAME(setVirtualBackgroundImage(rgba:width:height:));

/// Disables virtual background (blur, image, or dynamic texture replacement). Takes effect on the next frame.
- (void)clearVirtualBackground NS_SWIFT_NAME(clearVirtualBackground());

/// Sets an external Metal texture virtual background (e.g. live video frame or procedural scene).
/// Works with both AI segmentation virtual background and `chromaKey`. Passing nil clears the texture background.
- (void)setVirtualBackgroundTexture:(nullable id<MTLTexture>)texture
    NS_SWIFT_NAME(setVirtualBackgroundTexture(_:));

/// Sets a dynamic video `CVPixelBufferRef` (32BGRA, 420f, or 420v — e.g. from `AVPlayerItemVideoOutput`)
/// as the virtual background with zero CPU copy. Passing nil clears the background.
- (BOOL)setVirtualBackgroundPixelBuffer:(nullable CVPixelBufferRef)pixelBuffer error:(NSError **)error
    NS_SWIFT_NAME(setVirtualBackgroundPixelBuffer(_:));

/// Real-time GPU chroma key (green/blue screen); zero model dependency, preserved across `close`.
@property (nonatomic, copy) SnapBeautyChromaKeyParams *chromaKey;

/// Sets an external segmentation model file path (e.g. CDN lazy-downloaded `.tflite`).
/// Passing nil or an empty string reverts to the bundled model (if present). Preserved across `close`.
- (void)setSegmentationModelPath:(nullable NSString *)path NS_SWIFT_NAME(setSegmentationModelPath(_:));

/// Studio lighting and split-tone foreground/background grading; preserved across `close`.
@property (nonatomic, copy) SnapBeautyStudioLightingParams *studioLighting;

/// Model-free GPU low-light video enhancement (runs before face tracking & beauty); preserved across `close`.
@property (nonatomic, copy) SnapBeautyLowLightParams *lowLightEnhance;

/// Loads a 2D sticker / facial pendant pack from a directory containing `config.json` and `frames/*.png`
/// (or a direct `config.json` path). Passing nil or an empty string clears the sticker. Preserved across `close`.
- (BOOL)setStickerPath:(nullable NSString *)path error:(NSError **)error NS_SWIFT_NAME(setSticker(_:));

/// Clears the active 2D sticker / facial pendant.
- (void)clearSticker NS_SWIFT_NAME(clearSticker());

/// Sets a lightweight per-frame callback receiving sanitized `FaceAnchor` data for each tracked face.
/// Pass nil to disable. Preserved across `close`.
- (void)setFaceAnchorListener:(nullable void (^)(NSArray<SnapBeautyFaceAnchor *> *anchors))listener
    NS_SWIFT_NAME(setFaceAnchorListener(_:));

/// Optional encrypted SnapBeauty hand resource bundle path (e.g. `snapbeauty_hand.bundle`,
/// SBB1 container with embedded `manifest.json`, decrypted strictly in RAM).
/// On iOS 15+ / macOS 12+ Apple Vision ANE is used automatically when nil/empty (zero model size).
/// Preserved across `close`.
- (void)setHandBundle:(nullable NSString *)path NS_SWIFT_NAME(setHandBundle(_:));

/// Sets a lightweight per-frame callback receiving sanitized `HandAnchor` and debounced gesture data.
/// Requires the `Makeup` license feature. Pass nil to disable (zero idle overhead). Preserved across `close`.
- (void)setHandAnchorListener:(nullable void (^)(NSArray<SnapBeautyHandAnchor *> *anchors))listener
    NS_SWIFT_NAME(setHandAnchorListener(_:));

/// Optional path to `face_blendshapes.tflite` or encrypted `SBB1` blendshape bundle (or directory containing it).
/// Passing nil or empty string uses bundled asset or geometric fallback. Preserved across `close`.
- (void)setBlendshapeModelPath:(nullable NSString *)path NS_SWIFT_NAME(setBlendshapeModelPath(_:));

/// Registers a per-frame 52-dim ARKit-compatible Blendshape + 6DoF head pose callback for driving 3D avatars.
/// Pass nil to disable (zero idle overhead). Preserved across `close`.
- (void)setFaceBlendshapeListener:(nullable void (^)(NSArray<SnapBeautyFaceBlendshape *> *blendshapes))listener
    NS_SWIFT_NAME(setFaceBlendshapeListener(_:));

/// Loads a glTF 2.0 binary `.glb` / `.vrm` or encrypted `SBB1` 3D avatar bundle (or `":procedural"` test mesh)
/// and enables built-in cross-platform 3D Metal rendering. Passing nil/empty or `SnapBeautyAvatarModeOff` clears it.
/// Preserved across `close`.
- (BOOL)setAvatarAsset:(nullable NSString *)path
                  mode:(SnapBeautyAvatarMode)mode
                 error:(NSError **)error
    NS_SWIFT_NAME(setAvatarAsset(_:mode:));

/// Disables built-in 3D avatar rendering and releases avatar GPU resources.
- (void)clearAvatar NS_SWIFT_NAME(clearAvatar());

/// Processes one camera frame (`32BGRA`, `420f`, or `420v` NV12) and returns a shared Metal texture.
/// For AVCaptureVideoDataOutput both `kCVPixelFormatType_32BGRA` and `kCVPixelFormatType_420YpCbCr8BiPlanarFullRange`
/// / `kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange` are accepted with zero CPU copies.
/// On macOS request Metal compatibility (`kCVPixelBufferMetalCompatibilityKey: @YES`) so the buffer maps directly.
/// @param frontCamera  identifies the camera position of the stream. It only keys the session state:
///                     changing it resets tracking. The SDK never mirrors unless requested via the overload below.
/// @param timestamp   frame timestamp in nanoseconds (frames with the same timestamp reuse tracking).
/// @param showOriginal return the unprocessed input instead of the effect.
- (nullable id<MTLTexture>)processPixelBuffer:(CVPixelBufferRef)pixelBuffer
                                  frontCamera:(BOOL)frontCamera
                                    timestamp:(int64_t)timestamp
                                 showOriginal:(BOOL)showOriginal
                                        error:(NSError **)error
    NS_SWIFT_NAME(process(pixelBuffer:frontCamera:timestamp:showOriginal:));

/// Processes a `CVPixelBufferRef` (`32BGRA`, `420f`, or `420v`) with GPU clockwise `rotation` (0/90/180/270)
/// and `mirrorH`/`mirrorV` normalization into an upright shared Metal texture.
- (nullable id<MTLTexture>)processPixelBuffer:(CVPixelBufferRef)pixelBuffer
                                     rotation:(NSInteger)rotation
                                      mirrorH:(BOOL)mirrorH
                                      mirrorV:(BOOL)mirrorV
                                  frontCamera:(BOOL)frontCamera
                                    timestamp:(int64_t)timestamp
                                 showOriginal:(BOOL)showOriginal
                                        error:(NSError **)error
    NS_SWIFT_NAME(process(pixelBuffer:rotation:mirrorH:mirrorV:frontCamera:timestamp:showOriginal:));

/// Processes an existing `id<MTLTexture>` (BGRA8Unorm or RGBA8Unorm) with optional clockwise `rotation`
/// (0/90/180/270) and `mirrorH`/`mirrorV`, returning an upright shared Metal texture.
- (nullable id<MTLTexture>)processTexture:(id<MTLTexture>)texture
                                 rotation:(NSInteger)rotation
                                  mirrorH:(BOOL)mirrorH
                                  mirrorV:(BOOL)mirrorV
                              frontCamera:(BOOL)frontCamera
                                timestamp:(int64_t)timestamp
                             showOriginal:(BOOL)showOriginal
                                    error:(NSError **)error
    NS_SWIFT_NAME(process(texture:rotation:mirrorH:mirrorV:frontCamera:timestamp:showOriginal:));

/// Processes tightly packed YUV 4:2:0 bytes (`NV12` / `NV21` / `I420`, even dimensions 2..4096) on GPU
/// with optional clockwise `rotation` (0/90/180/270) and `mirrorH`/`mirrorV`.
/// Set `restoreOrientation` to YES for in-place RTC callbacks expecting sensor-oriented output dimensions.
- (nullable SnapBeautyYuvFrame *)processYuv:(NSData *)data
                                     format:(SnapBeautyPixelFormat)format
                                      width:(NSInteger)width
                                     height:(NSInteger)height
                                   rotation:(NSInteger)rotation
                                    mirrorH:(BOOL)mirrorH
                                    mirrorV:(BOOL)mirrorV
                                timestampNs:(int64_t)timestamp
                         restoreOrientation:(BOOL)restoreOrientation
                                      error:(NSError **)error
    NS_SWIFT_NAME(processYuv(_:format:width:height:rotation:mirrorH:mirrorV:timestampNs:restoreOrientation:));

/// Host camera/RTC bytes, upright tightly packed RGBA8, no mirror, dimensions 1-4096.
/// Nanosecond timestamps are nonnegative and monotonic. Output bytes are owned snapshots.
- (nullable SnapBeautyRgbaImage *)processRgba:(NSData *)data width:(NSInteger)width height:(NSInteger)height
                                timestampNs:(int64_t)timestamp error:(NSError **)error
    NS_SWIFT_NAME(processRgba(_:width:height:timestampNs:));
- (nullable SnapBeautyRgbaImage *)captureFrame:(NSError **)error NS_SWIFT_NAME(captureFrame());
- (nullable SnapBeautyRgbaImage *)captureTexture:(id<MTLTexture>)texture error:(NSError **)error NS_SWIFT_NAME(captureTexture(_:));
- (nullable SnapBeautyRgbaImage *)captureLipMask:(NSError **)error NS_SWIFT_NAME(captureLipMask());
- (nullable SnapBeautyRgbaImage *)captureLipInput:(NSError **)error NS_SWIFT_NAME(captureLipInput());
- (nullable NSString *)captureLipDebugJson NS_SWIFT_NAME(captureLipDebugJson());

@end

NS_ASSUME_NONNULL_END
