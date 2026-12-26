#pragma once

#include "DesktopSignatures.hpp"
#include <array>

namespace starrail::compatibility {

using desktop::compat::Instruction;
using desktop::compat::Signature;

inline constexpr std::array NativeKeyEventWords{
    Instruction{0xa9be4ff4, 0xffffffff}, Instruction{0xa9017bfd, 0xffffffff}, Instruction{0x910043fd, 0xffffffff},
    Instruction{0xaa0103f4, 0xffffffff}, Instruction{0xaa0003f3, 0xffffffff}, Instruction{0x90000008, 0x9f00001f},
    Instruction{0x91000108, 0xffc003ff}, Instruction{0xf9400100, 0xffffffff}, Instruction{0xb40000a0, 0xffffffff},
    Instruction{0x7100029f, 0xffffffff}, Instruction{0x1a9f07e2, 0xffffffff}, Instruction{0xaa1303e1, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000}, Instruction{0x394fe408, 0xffffffff},
    Instruction{0x34000088, 0xffffffff},
};
inline constexpr Signature NativeKeyEvent{0, 10, NativeKeyEventWords};

inline constexpr std::array KeyCommandsWords{
    Instruction{0xa9bc5ff8, 0xffffffff}, Instruction{0xa90157f6, 0xffffffff}, Instruction{0xa9024ff4, 0xffffffff},
    Instruction{0xa9037bfd, 0xffffffff}, Instruction{0x9100c3fd, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff},
    Instruction{0x90000015, 0x9f00001f}, Instruction{0xf94002a0, 0xffc003ff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xaa1d03fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xaa0003f3, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x34000300, 0xffffffff}, Instruction{0xf94002a0, 0xffc003ff},
    Instruction{0x94000000, 0xfc000000},
};
inline constexpr Signature KeyCommands{0, 1, KeyCommandsWords};

inline constexpr std::array CursorVisibilityWords{
    Instruction{0xa9be4ff4, 0xffffffff}, Instruction{0xa9017bfd, 0xffffffff}, Instruction{0x910043fd, 0xffffffff},
    Instruction{0x7100001f, 0xffffffff}, Instruction{0x1a9f07f3, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xf9400008, 0xffffffff}, Instruction{0xf9403502, 0xffffffff}, Instruction{0xaa1303e1, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd61f0040, 0xffffffff},
    Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xb9401c00, 0xffffffff},
};
inline constexpr Signature CursorVisibility{0, 10, CursorVisibilityWords};

inline constexpr std::array CursorLockWords{
    Instruction{0xa9be4ff4, 0xffffffff}, Instruction{0xa9017bfd, 0xffffffff}, Instruction{0x910043fd, 0xffffffff},
    Instruction{0xaa0003f3, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xaa1303e1, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0x14000000, 0xfc000000},
    Instruction{0xd10243ff, 0xffffffff}, Instruction{0xa9074ff4, 0xffffffff}, Instruction{0xa9087bfd, 0xffffffff},
    Instruction{0x910203fd, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff}, Instruction{0x90000008, 0x9f00001f},
    Instruction{0xf9400108, 0xffc003ff}, Instruction{0xf9400108, 0xffffffff}, Instruction{0xf81e83a8, 0xffffffff},
    Instruction{0x3900c3ff, 0xffffffff}, Instruction{0x9100c3e8, 0xffffffff}, Instruction{0x91002113, 0xffffffff},
    Instruction{0xf9001fff, 0xffffffff}, Instruction{0xf9002bff, 0xffffffff}, Instruction{0x52800988, 0xffffffff},
    Instruction{0xb9005be8, 0xffffffff}, Instruction{0x390103ff, 0xffffffff}, Instruction{0xf90033ff, 0xffffffff},
    Instruction{0xaa1303e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x3900c3ff, 0xffffffff},
    Instruction{0xf90033f4, 0xffffffff}, Instruction{0x9100c3e0, 0xffffffff},
};
inline constexpr Signature CursorLock{0, 7, CursorLockWords};

inline constexpr std::array StringNewWords{
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0xd10103ff, 0xffffffff}, Instruction{0xa9024ff4, 0xffffffff},
    Instruction{0xa9037bfd, 0xffffffff}, Instruction{0x9100c3fd, 0xffffffff}, Instruction{0x910023f4, 0xffffffff},
    Instruction{0x910023e8, 0xffffffff}, Instruction{0x52800001, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x39407fe8, 0xffffffff}, Instruction{0x13001d09, 0xffffffff},
};
inline constexpr Signature StringNew{0, 18, StringNewWords};

inline constexpr std::array TextPopulateWords{
    Instruction{0xd10643ff, 0xffffffff}, Instruction{0x6d0f3bef, 0xffffffff}, Instruction{0x6d1033ed, 0xffffffff},
    Instruction{0x6d112beb, 0xffffffff}, Instruction{0x6d1223e9, 0xffffffff}, Instruction{0xa9136ffc, 0xffffffff},
    Instruction{0xa91467fa, 0xffffffff}, Instruction{0xa9155ff8, 0xffffffff}, Instruction{0xa91657f6, 0xffffffff},
    Instruction{0xa9174ff4, 0xffffffff}, Instruction{0xa9187bfd, 0xffffffff}, Instruction{0x910603fd, 0xffffffff},
    Instruction{0xaa0303f3, 0xffffffff}, Instruction{0xf9400048, 0xffffffff}, Instruction{0xb4000ba8, 0xffffffff},
    Instruction{0xaa0203fa, 0xffffffff},
};
inline constexpr Signature TextPopulate{0, 2, TextPopulateWords};

inline constexpr std::array TextPopulate48Words{
    Instruction{0xd10603ff, 0xffffffff}, Instruction{0x6d0e3bef, 0xffffffff}, Instruction{0x6d0f33ed, 0xffffffff},
    Instruction{0x6d102beb, 0xffffffff}, Instruction{0x6d1123e9, 0xffffffff}, Instruction{0xa9126ffc, 0xffffffff},
    Instruction{0xa91367fa, 0xffffffff}, Instruction{0xa9145ff8, 0xffffffff}, Instruction{0xa91557f6, 0xffffffff},
    Instruction{0xa9164ff4, 0xffffffff}, Instruction{0xa9177bfd, 0xffffffff}, Instruction{0x9105c3fd, 0xffffffff},
    Instruction{0xaa0303f3, 0xffffffff}, Instruction{0xf9400048, 0xffffffff}, Instruction{0xb4000008, 0xff00001f},
    Instruction{0xaa0203fa, 0xffffffff}, Instruction{0xaa0103f5, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff},
    Instruction{0xf9400900, 0xffffffff}, Instruction{0xd2800001, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
};
inline constexpr Signature TextPopulate48{0, 2, TextPopulate48Words};

inline constexpr std::array MouseAxisWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0xd10283ff, 0xffffffff},
    Instruction{0x6d0723e9, 0xffffffff}, Instruction{0xa9084ff4, 0xffffffff}, Instruction{0xa9097bfd, 0xffffffff},
    Instruction{0x910243fd, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff}, Instruction{0x90000008, 0x9f00001f},
    Instruction{0xf9400108, 0xffc003ff}, Instruction{0xf9400108, 0xffffffff}, Instruction{0xf81d83a8, 0xffffffff},
    Instruction{0xf90003ff, 0xffffffff}, Instruction{0x3900c3ff, 0xffffffff}, Instruction{0x9100c3e8, 0xffffffff},
    Instruction{0x91002113, 0xffffffff},
};
inline constexpr Signature MouseAxis{2, 2, MouseAxisWords};

inline constexpr std::array MouseRawAxisWords{
    Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0x14000000, 0xfc000000}, Instruction{0xd10283ff, 0xffffffff},
    Instruction{0x6d0723e9, 0xffffffff}, Instruction{0xa9084ff4, 0xffffffff}, Instruction{0xa9097bfd, 0xffffffff},
    Instruction{0x910243fd, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff}, Instruction{0x90000008, 0x9f00001f},
    Instruction{0xf9400108, 0xffc003ff}, Instruction{0xf9400108, 0xffffffff}, Instruction{0xf81d83a8, 0xffffffff},
    Instruction{0xf90003ff, 0xffffffff}, Instruction{0x3900c3ff, 0xffffffff}, Instruction{0x9100c3e8, 0xffffffff},
    Instruction{0x91002113, 0xffffffff},
};
inline constexpr Signature MouseRawAxis{2, 0, MouseRawAxisWords};

inline constexpr std::array MousePresentWords{
    Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xa9bf7bfd, 0xffffffff},
    Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xa8c17bfd, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xa9bf7bfd, 0xffffffff},
    Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xa8c17bfd, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0x7100001f, 0xffffffff}, Instruction{0x1a9f07e0, 0xffffffff},
};
inline constexpr Signature MousePresent{0, 4, MousePresentWords};

inline constexpr std::array MousePositionWords{
    Instruction{0xd10103ff, 0xffffffff}, Instruction{0xa9024ff4, 0xffffffff}, Instruction{0xa9037bfd, 0xffffffff},
    Instruction{0x9100c3fd, 0xffffffff}, Instruction{0xaa0003f3, 0xffffffff}, Instruction{0xf9000fff, 0xffffffff},
    Instruction{0x910033e8, 0xffffffff}, Instruction{0x910063e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xf840c3e8, 0xffffffff}, Instruction{0xf9000268, 0xffffffff}, Instruction{0xb94017e8, 0xffffffff},
    Instruction{0xb9000a68, 0xffffffff}, Instruction{0xf9400fe0, 0xffffffff}, Instruction{0xb50000a0, 0xffffffff},
    Instruction{0xa9437bfd, 0xffffffff},
};
inline constexpr Signature MousePosition{0, 0, MousePositionWords};

inline constexpr std::array MouseScrollWords{
    Instruction{0xd100c3ff, 0xffffffff}, Instruction{0xa9014ff4, 0xffffffff}, Instruction{0xa9027bfd, 0xffffffff},
    Instruction{0x910083fd, 0xffffffff}, Instruction{0xaa0003f3, 0xffffffff}, Instruction{0xf90007ff, 0xffffffff},
    Instruction{0x910003e8, 0xffffffff}, Instruction{0x910023e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xa94003e8, 0xffffffff}, Instruction{0xf9000268, 0xffffffff}, Instruction{0xb50000a0, 0xffffffff},
    Instruction{0xa9427bfd, 0xffffffff}, Instruction{0xa9414ff4, 0xffffffff}, Instruction{0x9100c3ff, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff},
};
inline constexpr Signature MouseScroll{0, 0, MouseScrollWords};

inline constexpr std::array FrameCountWrapperWords{
    Instruction{0x90000008, 0x9f00001f}, Instruction{0x91000108, 0xffc003ff}, Instruction{0xf9400100, 0xffc003ff},
    Instruction{0xd61f0000, 0xffffffff}, Instruction{0x90000008, 0x9f00001f}, Instruction{0x91000108, 0xffc003ff},
    Instruction{0xf9400100, 0xffc003ff}, Instruction{0xd61f0000, 0xffffffff}, Instruction{0x90000008, 0x9f00001f},
    Instruction{0x91000108, 0xffc003ff}, Instruction{0xf9400100, 0xffc003ff}, Instruction{0xd61f0000, 0xffffffff},
    Instruction{0x90000008, 0x9f00001f}, Instruction{0x91000108, 0xffc003ff}, Instruction{0xf9400100, 0xffc003ff},
    Instruction{0xd61f0000, 0xffffffff}, Instruction{0x90000008, 0x9f00001f}, Instruction{0x91000108, 0xffc003ff},
    Instruction{0xf9400100, 0xffc003ff}, Instruction{0xd61f0000, 0xffffffff}, Instruction{0xd10103ff, 0xffffffff},
    Instruction{0x6d0123e9, 0xffffffff}, Instruction{0xa9024ff4, 0xffffffff}, Instruction{0xa9037bfd, 0xffffffff},
};
inline constexpr Signature FrameCountWrapper{0, 20, FrameCountWrapperWords};

inline constexpr std::array FrameCountTargetWords{
    Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xb940b800, 0xffffffff}, Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xb940c000, 0xffffffff}, Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x94000000, 0xfc000000},
};
inline constexpr Signature FrameCountTarget{0, 5, FrameCountTargetWords};


inline constexpr std::array LayoutAWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000160, 0xffffffff}, Instruction{0xf95c3300, 0xffffffff},
    Instruction{0x3942fc08, 0xffffffff}, Instruction{0x34004888, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x370000c0, 0xffffffff}, Instruction{0xf95c3300, 0xffffffff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x34004a68, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x340007c0, 0xffffffff},
    Instruction{0x52800015, 0xffffffff}, Instruction{0x528a7516, 0xffffffff}, Instruction{0x72a00036, 0xffffffff},
    Instruction{0x52883977, 0xffffffff},
};
inline constexpr Signature LayoutA{0, 15, LayoutAWords};

inline constexpr std::array LayoutBWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000160, 0xffffffff}, Instruction{0xf95c3300, 0xffffffff},
    Instruction{0x3942fc08, 0xffffffff}, Instruction{0x34003aa8, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x370000c0, 0xffffffff}, Instruction{0xf95c3300, 0xffffffff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x34003c88, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x34000300, 0xffffffff},
    Instruction{0xf9402680, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x1e204008, 0xffffffff},
    Instruction{0x1e202008, 0xffffffff},
};
inline constexpr Signature LayoutB{0, 2, LayoutBWords};

inline constexpr std::array LayoutCWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x360000a0, 0xffffffff}, Instruction{0x52800020, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xf95c3260, 0xffffffff}, Instruction{0x3942fc08, 0xffffffff}, Instruction{0x340002a8, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x528c7180, 0xffffffff}, Instruction{0x72a00140, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xb4000200, 0xffffffff},
};
inline constexpr Signature LayoutC{0, 4, LayoutCWords};

inline constexpr std::array SuppressNavigationWords{
    Instruction{0x3900c01f, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xb40002c0, 0xffffffff},
    Instruction{0x3900c41f, 0xffffffff}, Instruction{0xa9427bfd, 0xffffffff}, Instruction{0xa9414ff4, 0xffffffff},
    Instruction{0xa8c357f6, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000},
};
inline constexpr Signature SuppressNavigation{0, 5, SuppressNavigationWords};

inline constexpr std::array CursorShowWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000180, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x34000140, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x37000100, 0xffffffff},
    Instruction{0x39408668, 0xffffffff}, Instruction{0x370000c8, 0xffffffff}, Instruction{0x52800034, 0xffffffff},
    Instruction{0x39008674, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x39008274, 0xffffffff}, Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff},
};
inline constexpr Signature CursorShow{0, 14, CursorShowWords};

inline constexpr std::array CursorHideWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000240, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x340000e0, 0xffffffff}, Instruction{0x529efa08, 0xffffffff}, Instruction{0xf8686a80, 0xffffffff},
    Instruction{0x3942fc08, 0xffffffff}, Instruction{0x340002c8, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x37000140, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x34000100, 0xffffffff},
    Instruction{0x39408668, 0xffffffff}, Instruction{0x370000c8, 0xffffffff}, Instruction{0x52800034, 0xffffffff},
    Instruction{0x39008674, 0xffffffff},
};
inline constexpr Signature CursorHide{0, 4, CursorHideWords};

inline constexpr std::array CursorControlWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000160, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x34000120, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x370000e0, 0xffffffff},
    Instruction{0x39408268, 0xffffffff}, Instruction{0x370000a8, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x52800028, 0xffffffff}, Instruction{0x39008268, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xaa1303e0, 0xffffffff},
};
inline constexpr Signature CursorControl{0, 13, CursorControlWords};

inline constexpr std::array CursorRefreshWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x370004e0, 0xffffffff}, Instruction{0x39408668, 0xffffffff},
    Instruction{0x370004a8, 0xffffffff}, Instruction{0xf964fa80, 0xffffffff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x34000588, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xb4000580, 0xffffffff},
    Instruction{0x3940b408, 0xffffffff}, Instruction{0x7100051f, 0xffffffff}, Instruction{0x540003a1, 0xffffffff},
    Instruction{0xf9572e80, 0xffffffff}, Instruction{0x3942fc08, 0xffffffff}, Instruction{0x340004e8, 0xffffffff},
    Instruction{0x90000008, 0x9f00001f},
};
inline constexpr Signature CursorRefresh{0, 4, CursorRefreshWords};

inline constexpr std::array CursorResetWords{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x36000060, 0xffffffff}, Instruction{0x52800008, 0xffffffff},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x39408268, 0xffffffff}, Instruction{0x12000100, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0x5297fb40, 0xffffffff}, Instruction{0x72a00100, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xb4000120, 0xffffffff}, Instruction{0xaa1303e1, 0xffffffff}, Instruction{0xa9417bfd, 0xffffffff},
    Instruction{0xa8c24ff4, 0xffffffff},
};
inline constexpr Signature CursorReset{0, 7, CursorResetWords};


// 4.8 changed the layout checks and reordered the two cursor flags between
// regions. Ignore relocation and metadata indices, then check shared call
// targets and the correspondence of every flag read/write before enabling input.
inline constexpr std::array LayoutA48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000160, 0xffffffff}, Instruction{0xf9400300, 0xffc003ff},
    Instruction{0x3942fc08, 0xffffffff}, Instruction{0x34000008, 0xff00001f}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x370000c0, 0xffffffff}, Instruction{0xf9400300, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x34000008, 0xff00001f}, Instruction{0x94000000, 0xfc000000}, Instruction{0x34000000, 0xff00001f},
    Instruction{0x52800015, 0xffffffff}, Instruction{0x52800016, 0xffe0001f}, Instruction{0x72a00016, 0xffe0001f},
    Instruction{0x52800017, 0xffe0001f}, Instruction{0x52800019, 0xffe0001f}, Instruction{0x72a00019, 0xffe0001f},
    Instruction{0x5280001b, 0xffe0001f}, Instruction{0x510006a8, 0xffffffff},
};
inline constexpr Signature LayoutA48{0, 12, LayoutA48Words};

inline constexpr std::array LayoutB48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000160, 0xffffffff}, Instruction{0xf9400300, 0xffc003ff},
    Instruction{0x3942fc08, 0xffffffff}, Instruction{0x34000008, 0xff00001f}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x370000c0, 0xffffffff}, Instruction{0xf9400300, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x34000008, 0xff00001f}, Instruction{0x94000000, 0xfc000000}, Instruction{0x34000000, 0xff00001f},
    Instruction{0xf9402680, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x4ea01c08, 0xffffffff},
    Instruction{0x1e202008, 0xffffffff}, Instruction{0x54000260, 0xffffffff},
};
inline constexpr Signature LayoutB48{0, 14, LayoutB48Words};

inline constexpr std::array LayoutC48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x360000a0, 0xffffffff}, Instruction{0x52800020, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xf9400260, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff}, Instruction{0x340002a8, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x52800000, 0xffe0001f}, Instruction{0x72a00140, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xb4000200, 0xffffffff},
};
inline constexpr Signature LayoutC48{0, 4, LayoutC48Words};

inline constexpr std::array SuppressNavigation48Words{
    Instruction{0x3900c01f, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xb40002e0, 0xffffffff},
    Instruction{0x3900c41f, 0xffffffff}, Instruction{0xa9427bfd, 0xffffffff}, Instruction{0xa9414ff4, 0xffffffff},
    Instruction{0xa8c357f6, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xf94002a8, 0xffffffff}, Instruction{0x14000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x94000000, 0xfc000000},
};
inline constexpr Signature SuppressNavigation48{0, 0, SuppressNavigation48Words};

inline constexpr std::array CursorShow48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000180, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x34000140, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x37000100, 0xffffffff},
    Instruction{0x39406268, 0xfffffbff}, Instruction{0x370000c8, 0xffffffff}, Instruction{0x52800034, 0xffffffff},
    Instruction{0x39006274, 0xfffffbff}, Instruction{0xaa1303e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x39006274, 0xfffffbff}, Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff},
};
inline constexpr Signature CursorShow48{0, 8, CursorShow48Words};

inline constexpr std::array CursorHide48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000220, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x340000c0, 0xffffffff}, Instruction{0xf9400280, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x340002c8, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x37000140, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x34000100, 0xffffffff}, Instruction{0x39406268, 0xfffffbff},
    Instruction{0x370000c8, 0xffffffff}, Instruction{0x52800034, 0xffffffff}, Instruction{0x39006274, 0xfffffbff},
    Instruction{0xaa1303e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x39006274, 0xfffffbff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
};
inline constexpr Signature CursorHide48{0, 13, CursorHide48Words};

inline constexpr std::array CursorControl48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x37000160, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x34000120, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x370000e0, 0xffffffff},
    Instruction{0x39406268, 0xfffffbff}, Instruction{0x370000a8, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x52800028, 0xffffffff}, Instruction{0x39006268, 0xfffffbff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xaa1303e0, 0xffffffff},
};
inline constexpr Signature CursorControl48{0, 10, CursorControl48Words};

inline constexpr std::array CursorRefresh48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x370004e0, 0xffffffff}, Instruction{0x39406268, 0xfffffbff},
    Instruction{0x370004a8, 0xffffffff}, Instruction{0xf9400280, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x34000588, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xb4000580, 0xffffffff},
    Instruction{0x39400008, 0xffc003ff}, Instruction{0x7100051f, 0xffffffff}, Instruction{0x540003a1, 0xffffffff},
    Instruction{0xf9400280, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff}, Instruction{0x340004e8, 0xffffffff},
    Instruction{0x90000008, 0x9f00001f},
};
inline constexpr Signature CursorRefresh48{0, 3, CursorRefresh48Words};

inline constexpr std::array CursorReset48Words{
    Instruction{0x94000000, 0xfc000000}, Instruction{0x36000060, 0xffffffff}, Instruction{0x52800008, 0xffffffff},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x39406268, 0xfffffbff}, Instruction{0x12000100, 0xffffffff},
    Instruction{0xa9417bfd, 0xffffffff}, Instruction{0xa8c24ff4, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0x52800000, 0xffe0001f}, Instruction{0x72a00100, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xb4000120, 0xffffffff}, Instruction{0xaa1303e1, 0xffffffff}, Instruction{0xa9417bfd, 0xffffffff},
    Instruction{0xa8c24ff4, 0xffffffff},
};
inline constexpr Signature CursorReset48{0, 5, CursorReset48Words};

inline constexpr std::array ManagedClassMethodsWords{
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0xa9be4ff4, 0xffffffff}, Instruction{0xa9017bfd, 0xffffffff},
    Instruction{0x910043fd, 0xffffffff}, Instruction{0x52800021, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xaa0003f3, 0xffffffff}, Instruction{0x39430808, 0xffffffff}, Instruction{0x37300068, 0xffffffff},
    Instruction{0xaa1303e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xaa1303e0, 0xffffffff},
};
inline constexpr Signature ManagedClassMethods{0, 14, ManagedClassMethodsWords};

inline constexpr std::array ManagedMethodCountWords{
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0xa9bf7bfd, 0xffffffff},
    Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xa8c17bfd, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xd2800000, 0xffffffff}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0xf9400008, 0xffffffff}, Instruction{0xb940c108, 0xffffffff}, Instruction{0x7216011f, 0xffffffff},
    Instruction{0x928001e8, 0xffffffff}, Instruction{0x9a8803e8, 0xffffffff}, Instruction{0x8b080021, 0xffffffff},
};
inline constexpr Signature ManagedMethodCount{0, 9, ManagedMethodCountWords};

} // namespace starrail::compatibility
