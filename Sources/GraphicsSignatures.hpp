#pragma once

#include "DesktopSignatures.hpp"
#include <array>

namespace starrail::compatibility {

using desktop::compat::Instruction;
using desktop::compat::Signature;

inline constexpr std::array RefreshDropdownWords{
    Instruction{0xd10103ff, 0xffffffff}, Instruction{0xa90157f6, 0xffffffff}, Instruction{0xa9024ff4, 0xffffffff},
    Instruction{0xa9037bfd, 0xffffffff}, Instruction{0x9100c3fd, 0xffffffff}, Instruction{0xaa0003f3, 0xffffffff},
    Instruction{0x90000008, 0x9f00001f}, Instruction{0x91000108, 0xffc003ff}, Instruction{0x52800009, 0xff80001f},
    Instruction{0x72800009, 0xff80001f}, Instruction{0xf8696900, 0xffffffff}, Instruction{0x3942fc08, 0xffffffff},
    Instruction{0x34000008, 0xff00001f}, Instruction{0xf9409e68, 0xffffffff}, Instruction{0xb4000008, 0xff00001f},
    Instruction{0xf9400915, 0xffffffff},
};
inline constexpr Signature RefreshDropdown{0, 1, RefreshDropdownWords};

inline constexpr std::array OpenDropdownBodyWords{
    Instruction{0xa937ffbf, 0xffffffff}, Instruction{0xa936ffbf, 0xffffffff}, Instruction{0xa935ffbf, 0xffffffff},
    Instruction{0xa90affff, 0xffffffff}, Instruction{0xa909ffff, 0xffffffff}, Instruction{0xf9004bff, 0xffffffff},
    Instruction{0xb9008bff, 0xffffffff}, Instruction{0xa907ffff, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x34006860, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x34006800, 0xffffffff}, Instruction{0xf940ae68, 0xffffffff},
    Instruction{0xb40000a8, 0xffffffff},
};
inline constexpr Signature OpenDropdownBody{0, 6, OpenDropdownBodyWords};

inline constexpr std::array SetDropdownValueWords{
    Instruction{0xd100c3ff, 0xffffffff}, Instruction{0xa9014ff4, 0xffffffff}, Instruction{0xa9027bfd, 0xffffffff},
    Instruction{0x910083fd, 0xffffffff}, Instruction{0xaa0103f3, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff},
    Instruction{0xf9400001, 0xffffffff}, Instruction{0xb940c020, 0xffffffff}, Instruction{0x36880180, 0xffffffff},
    Instruction{0xf9400028, 0xffffffff}, Instruction{0xf940b104, 0xffffffff}, Instruction{0x369801c0, 0xffffffff},
    Instruction{0xaa1403e0, 0xffffffff}, Instruction{0xaa1303e1, 0xffffffff}, Instruction{0x52800022, 0xffffffff},
    Instruction{0xd2800003, 0xffffffff},
};
inline constexpr Signature SetDropdownValue{0, 0, SetDropdownValueWords};

inline constexpr std::array DisableDropdownWords{
    Instruction{0xa9bd57f6, 0xffffffff}, Instruction{0xa9014ff4, 0xffffffff}, Instruction{0xa9027bfd, 0xffffffff},
    Instruction{0x910083fd, 0xffffffff}, Instruction{0xaa0003f3, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xf940b268, 0xffffffff}, Instruction{0xb4000208, 0xffffffff}, Instruction{0xf9400900, 0xffffffff},
    Instruction{0xd2800001, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x34000180, 0xffffffff},
    Instruction{0xf940b274, 0xffffffff}, Instruction{0xf9400261, 0xffffffff}, Instruction{0xb940c020, 0xffffffff},
    Instruction{0x368801c0, 0xffffffff}, Instruction{0xf9400028, 0xffffffff}, Instruction{0xf940c515, 0xffffffff},
    Instruction{0x36980200, 0xffffffff}, Instruction{0xaa1303e0, 0xffffffff},
};
inline constexpr Signature DisableDropdown{0, 1, DisableDropdownWords};

inline constexpr std::array SelectDropdownWords{
    Instruction{0xa9bd57f6, 0xffffffff}, Instruction{0xa9014ff4, 0xffffffff}, Instruction{0xa9027bfd, 0xffffffff},
    Instruction{0x910083fd, 0xffffffff}, Instruction{0xb4000661, 0xffffffff}, Instruction{0xaa0103f4, 0xffffffff},
    Instruction{0xaa0003f3, 0xffffffff}, Instruction{0x39448028, 0xffffffff}, Instruction{0x37000088, 0xffffffff},
    Instruction{0xaa1403e0, 0xffffffff}, Instruction{0x52800021, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xaa1403e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0xb4000540, 0xffffffff},
    Instruction{0xaa0003f4, 0xffffffff},
};
inline constexpr Signature SelectDropdown{0, 1, SelectDropdownWords};

inline constexpr std::array ConfigureDesktopCameraWords{
    Instruction{0xa9bb67fa, 0xffffffff}, Instruction{0xa9015ff8, 0xffffffff}, Instruction{0xa90257f6, 0xffffffff},
    Instruction{0xa9034ff4, 0xffffffff}, Instruction{0xa9047bfd, 0xffffffff}, Instruction{0x910103fd, 0xffffffff},
    Instruction{0xaa0003f3, 0xffffffff}, Instruction{0xf9402000, 0xffffffff}, Instruction{0xb4000000, 0xff00001f},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x7100041f, 0xffffffff}, Instruction{0x54000001, 0xff00001f},
    Instruction{0x90000018, 0x9f00001f}, Instruction{0x91000318, 0xffc003ff}, Instruction{0xf9400300, 0xffc003ff},
    Instruction{0x3942fc08, 0xffffffff},
};
inline constexpr Signature ConfigureDesktopCamera{0, 1, ConfigureDesktopCameraWords};

inline constexpr std::array ApplyDesktopCameraWords{
    Instruction{0xd10143ff, 0xffffffff}, Instruction{0xa9015ff8, 0xffffffff}, Instruction{0xa90257f6, 0xffffffff},
    Instruction{0xa9034ff4, 0xffffffff}, Instruction{0xa9047bfd, 0xffffffff}, Instruction{0x910103fd, 0xffffffff},
    Instruction{0x39400048, 0xffffffff}, Instruction{0x7100051f, 0xffffffff}, Instruction{0x54000001, 0xff00001f},
    Instruction{0xaa0103f5, 0xffffffff}, Instruction{0xb4000001, 0xff00001f}, Instruction{0xaa0203f4, 0xffffffff},
    Instruction{0xaa0003f3, 0xffffffff}, Instruction{0xaa1503e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x7100041f, 0xffffffff},
};
inline constexpr Signature ApplyDesktopCamera{0, 0, ApplyDesktopCameraWords};

inline constexpr std::array BuildDesktopPostProcessingWords{
    Instruction{0xd10683ff, 0xffffffff}, Instruction{0x6d122beb, 0xffffffff}, Instruction{0x6d1323e9, 0xffffffff},
    Instruction{0xa9146ffc, 0xffffffff}, Instruction{0xa91567fa, 0xffffffff}, Instruction{0xa9165ff8, 0xffffffff},
    Instruction{0xa91757f6, 0xffffffff}, Instruction{0xa9184ff4, 0xffffffff}, Instruction{0xa9197bfd, 0xffffffff},
    Instruction{0x910643fd, 0xffffffff}, Instruction{0xaa0103f3, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff},
    Instruction{0x4f00e400, 0xffffffff}, Instruction{0xad3b83a0, 0xffffffff}, Instruction{0x3c9603a0, 0xffffffff},
    Instruction{0x90000018, 0x9f00001f},
};
inline constexpr Signature BuildDesktopPostProcessing{0, 2, BuildDesktopPostProcessingWords};

inline constexpr std::array RoundDesktopSceneWords{
    Instruction{0xd100c3ff, 0xffffffff}, Instruction{0x6d0123e9, 0xffffffff}, Instruction{0xa9027bfd, 0xffffffff},
    Instruction{0x910083fd, 0xffffffff}, Instruction{0x1e204009, 0xffffffff}, Instruction{0x1e22c008, 0xffffffff},
    Instruction{0x910023e0, 0xffffffff}, Instruction{0x1e604100, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0x1e202128, 0xffffffff}, Instruction{0x5400010a, 0xffffffff}, Instruction{0x1e7c1001, 0xffffffff},
    Instruction{0x1e612000, 0xffffffff}, Instruction{0x540001e1, 0xffffffff}, Instruction{0xfd4007e0, 0xffffffff},
    Instruction{0x9e780008, 0xffffffff}, Instruction{0x1e7e1001, 0xffffffff}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x1e6c1001, 0xffffffff}, Instruction{0x1e612000, 0xffffffff}, Instruction{0x54000161, 0xffffffff},
    Instruction{0xfd4007e0, 0xffffffff}, Instruction{0x9e780008, 0xffffffff}, Instruction{0x1e6e1001, 0xffffffff},
    Instruction{0x1e612801, 0xffffffff}, Instruction{0xf240011f, 0xffffffff}, Instruction{0x1e610c00, 0xffffffff},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x1e612900, 0xffffffff}, Instruction{0x1e64c000, 0xffffffff},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x1e612900, 0xffffffff}, Instruction{0x1e654000, 0xffffffff},
    Instruction{0x1e780008, 0xffffffff}, Instruction{0xd2effe09, 0xffffffff}, Instruction{0x9e670121, 0xffffffff},
    Instruction{0x1e612000, 0xffffffff}, Instruction{0x1a8803e0, 0xffffffff}, Instruction{0xa9427bfd, 0xffffffff},
    Instruction{0x6d4123e9, 0xffffffff}, Instruction{0x9100c3ff, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0x1e202008, 0xffffffff}, Instruction{0x1e2e1000, 0xffffffff}, Instruction{0x1e3e1001, 0xffffffff},
    Instruction{0x1e20bc20, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0x1e212000, 0xffffffff},
};
inline constexpr Signature RoundDesktopScene{0, 0, RoundDesktopSceneWords};

inline constexpr std::array SetOptionTextWords{
    Instruction{0xf9000801, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xf9400c00, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xf9000c01, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0xb9402000, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xb9002001, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xa9bd57f6, 0xffffffff}, Instruction{0xa9014ff4, 0xffffffff},
    Instruction{0xa9027bfd, 0xffffffff}, Instruction{0x910083fd, 0xffffffff}, Instruction{0xaa0203f3, 0xffffffff},
    Instruction{0xaa0103f4, 0xffffffff},
};
inline constexpr Signature SetOptionText{0, 1, SetOptionTextWords};

inline constexpr std::array SpotArrayNewWords{
    Instruction{0x2a0103e1, 0xffffffff}, Instruction{0x14000000, 0xfc000000}, Instruction{0xd2800002, 0xffffffff},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0xa9bf7bfd, 0xffffffff},
    Instruction{0x910003fd, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x52000000, 0xffffffff},
    Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0xd10103ff, 0xffffffff},
    Instruction{0xa9024ff4, 0xffffffff}, Instruction{0xa9037bfd, 0xffffffff}, Instruction{0x9100c3fd, 0xffffffff},
    Instruction{0x910023f3, 0xffffffff},
};
inline constexpr Signature SpotArrayNew{0, 10, SpotArrayNewWords};

inline constexpr std::array SpotWriteBarrierWords{
    Instruction{0xf9000022, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0xa9bf7bfd, 0xffffffff}, Instruction{0x910003fd, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0xa8c17bfd, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0x94000000, 0xfc000000}, Instruction{0x94000000, 0xfc000000}, Instruction{0xd2800000, 0xffffffff},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000},
    Instruction{0x14000000, 0xfc000000}, Instruction{0x14000000, 0xfc000000}, Instruction{0xf9400008, 0xffffffff},
    Instruction{0xb940c108, 0xffffffff}, Instruction{0x7216011f, 0xffffffff}, Instruction{0x928001e8, 0xffffffff},
    Instruction{0x9a8803e8, 0xffffffff}, Instruction{0x8b080021, 0xffffffff}, Instruction{0x14000000, 0xfc000000},
    Instruction{0xf9400008, 0xffffffff},
};
inline constexpr Signature SpotWriteBarrier{0, 1, SpotWriteBarrierWords};

inline constexpr std::array RefreshDropdown48Words{
    Instruction{0xd10103ff, 0xffffffff}, Instruction{0xa90157f6, 0xffffffff}, Instruction{0xa9024ff4, 0xffffffff},
    Instruction{0xa9037bfd, 0xffffffff}, Instruction{0x9100c3fd, 0xffffffff}, Instruction{0xaa0003f3, 0xffffffff},
    Instruction{0x90000008, 0x9f00001f}, Instruction{0x91000108, 0xffc003ff}, Instruction{0x91400109, 0xffc003ff},
    Instruction{0xf9400120, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff}, Instruction{0x34000008, 0xff00001f},
    Instruction{0xf9409e68, 0xffffffff}, Instruction{0xb4000008, 0xff00001f}, Instruction{0xf9400915, 0xffffffff},
    Instruction{0xb4000015, 0xff00001f}, Instruction{0xb9401aa8, 0xffffffff}, Instruction{0x71000502, 0xffffffff},
    Instruction{0x5400022b, 0xffffffff}, Instruction{0xb9413260, 0xffffffff},
};
inline constexpr Signature RefreshDropdown48{0, 12, RefreshDropdown48Words};

inline constexpr std::array OpenDropdown48Words{
    Instruction{0xd10703ff, 0xffffffff}, Instruction{0x6d142beb, 0xffffffff}, Instruction{0x6d1523e9, 0xffffffff},
    Instruction{0xa9166ffc, 0xffffffff}, Instruction{0xa91767fa, 0xffffffff}, Instruction{0xa9185ff8, 0xffffffff},
    Instruction{0xa91957f6, 0xffffffff}, Instruction{0xa91a4ff4, 0xffffffff}, Instruction{0xa91b7bfd, 0xffffffff},
    Instruction{0x9106c3fd, 0xffffffff}, Instruction{0xaa0003f3, 0xffffffff}, Instruction{0x90000008, 0x9f00001f},
    Instruction{0xf9400108, 0xffc003ff}, Instruction{0xf9400108, 0xffffffff}, Instruction{0xf81783a8, 0xffffffff},
    Instruction{0x90000008, 0x9f00001f}, Instruction{0x91000108, 0xffc003ff}, Instruction{0x52800009, 0xffe0001f},
    Instruction{0x38696908, 0xffffffff}, Instruction{0x36000008, 0xfff8001f}, Instruction{0xa934ffbf, 0xffffffff},
    Instruction{0xa933ffbf, 0xffffffff}, Instruction{0xa90dffff, 0xffffffff}, Instruction{0xa90cffff, 0xffffffff},
    Instruction{0xa90bffff, 0xffffffff}, Instruction{0xb81703bf, 0xffffffff}, Instruction{0xf81683bf, 0xffffffff},
    Instruction{0xf9005bff, 0xffffffff}, Instruction{0xb900abff, 0xffffffff}, Instruction{0xa909ffff, 0xffffffff},
    Instruction{0xaa1303e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x340066a0, 0xffffffff},
    Instruction{0xaa1303e0, 0xffffffff}, Instruction{0x94000000, 0xfc000000}, Instruction{0x34006640, 0xffffffff},
    Instruction{0xf940ae68, 0xffffffff}, Instruction{0xb40000a8, 0xffffffff},
};
inline constexpr Signature OpenDropdown48{0, 22, OpenDropdown48Words};

inline constexpr std::array BuildDesktopPostProcessing48Words{
    Instruction{0xd10503ff, 0xffffffff}, Instruction{0x6d0c2beb, 0xffffffff}, Instruction{0x6d0d23e9, 0xffffffff},
    Instruction{0xa90e6ffc, 0xffffffff}, Instruction{0xa90f67fa, 0xffffffff}, Instruction{0xa9105ff8, 0xffffffff},
    Instruction{0xa91157f6, 0xffffffff}, Instruction{0xa9124ff4, 0xffffffff}, Instruction{0xa9137bfd, 0xffffffff},
    Instruction{0x9104c3fd, 0xffffffff}, Instruction{0xaa0103f3, 0xffffffff}, Instruction{0xaa0003f4, 0xffffffff},
    Instruction{0x4f00e400, 0xffffffff}, Instruction{0xad0503e0, 0xffffffff}, Instruction{0x3d8027e0, 0xffffffff},
    Instruction{0x90000018, 0x9f00001f}, Instruction{0x91000318, 0xffc003ff}, Instruction{0x91400308, 0xffc003ff},
    Instruction{0xf9400100, 0xffc003ff}, Instruction{0x3942fc08, 0xffffffff},
};
inline constexpr Signature BuildDesktopPostProcessing48{0, 2, BuildDesktopPostProcessing48Words};

inline constexpr std::array RoundDesktopScene48Words{
    Instruction{0xd100c3ff, 0xffffffff}, Instruction{0x6d0123e9, 0xffffffff}, Instruction{0xa9027bfd, 0xffffffff},
    Instruction{0x910083fd, 0xffffffff}, Instruction{0x4ea01c08, 0xffffffff}, Instruction{0x1e22c009, 0xffffffff},
    Instruction{0x910023e0, 0xffffffff}, Instruction{0x4ea91d20, 0xffffffff}, Instruction{0x94000000, 0xfc000000},
    Instruction{0xfd4007e1, 0xffffffff}, Instruction{0x1e7c1002, 0xffffffff}, Instruction{0x1e622923, 0xffffffff},
    Instruction{0x1e64c063, 0xffffffff}, Instruction{0x9e780028, 0xffffffff}, Instruction{0x1e7e1004, 0xffffffff},
    Instruction{0x1e642824, 0xffffffff}, Instruction{0xf240011f, 0xffffffff}, Instruction{0x1e640c24, 0xffffffff},
    Instruction{0x1e622000, 0xffffffff}, Instruction{0x1e641c62, 0xffffffff}, Instruction{0x1e6c1003, 0xffffffff},
    Instruction{0x1e632924, 0xffffffff}, Instruction{0x1e654084, 0xffffffff}, Instruction{0x1e6e1005, 0xffffffff},
    Instruction{0x1e652825, 0xffffffff}, Instruction{0xf240011f, 0xffffffff}, Instruction{0x1e650c21, 0xffffffff},
    Instruction{0x1e632000, 0xffffffff}, Instruction{0x1e611c80, 0xffffffff}, Instruction{0x1e202108, 0xffffffff},
    Instruction{0x1e60bc40, 0xffffffff}, Instruction{0x1e780008, 0xffffffff}, Instruction{0xd2effe09, 0xffffffff},
    Instruction{0x9e670121, 0xffffffff}, Instruction{0x1e612000, 0xffffffff}, Instruction{0x1a8803e0, 0xffffffff},
    Instruction{0xa9427bfd, 0xffffffff}, Instruction{0x6d4123e9, 0xffffffff}, Instruction{0x9100c3ff, 0xffffffff},
    Instruction{0xd65f03c0, 0xffffffff}, Instruction{0x1e202008, 0xffffffff}, Instruction{0x1e2e1000, 0xffffffff},
    Instruction{0x1e3e1001, 0xffffffff}, Instruction{0x1e20bc20, 0xffffffff}, Instruction{0xd65f03c0, 0xffffffff},
    Instruction{0x1e212000, 0xffffffff}, Instruction{0x540000a4, 0xffffffff}, Instruction{0x1e222000, 0xffffffff},
};
inline constexpr Signature RoundDesktopScene48{0, 31, RoundDesktopScene48Words};

} // namespace starrail::compatibility
