#!/bin/zsh
set -eu

project_dir="${0:A:h:h}"
output_dir="${1:-$project_dir/.build}"
mkdir -p "$output_dir"
xcrun clang++ -std=c++17 -Wall -Wextra -Werror -I"$project_dir/Sources" \
    "$project_dir/Tests/DesktopStateTests.cpp" -o "$output_dir/DesktopStateTests"
"$output_dir/DesktopStateTests"

xcrun clang++ -std=c++20 -Wall -Wextra -Werror -I"$project_dir/Sources" \
    "$project_dir/Tests/DesktopCompatibilityTests.cpp" -o "$output_dir/DesktopCompatibilityTests"
"$output_dir/DesktopCompatibilityTests"

xcrun clang++ -std=c++20 -Wall -Wextra -Werror -I"$project_dir/Sources" \
    "$project_dir/Tests/WheelInputTests.cpp" -o "$output_dir/WheelInputTests"
"$output_dir/WheelInputTests"

xcrun clang++ -std=c++20 -Wall -Wextra -Werror -I"$project_dir/Sources" \
    "$project_dir/Tests/UnityListsTests.cpp" -o "$output_dir/UnityListsTests"
"$output_dir/UnityListsTests"

xcrun clang++ -std=c++20 -fobjc-arc -Wall -Wextra -Werror -I"$project_dir/Sources" \
    -framework AppKit -framework CoreGraphics "$project_dir/Tests/MacWheelTests.mm" -o "$output_dir/MacWheelTests"
"$output_dir/MacWheelTests"
