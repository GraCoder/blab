# 只编译实验使用的函数，避免引入完整的 Blender 运行环境。
set(output "// SPDX-FileCopyrightText: 2001-2002 NaN Holding BV. All rights reserved.
// SPDX-License-Identifier: GPL-2.0-or-later
#include <algorithm>
#include <BLI_math_geom.h>
#include <BLI_math_vector.h>
namespace blender {
")
function(extract file signature)
  set(path "${src}/blenlib/intern/${file}.cc")
  if(file STREQUAL "MOD_simpledeform")
    set(path "${src}/modifiers/intern/${file}.cc")
  endif()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${path}")
  file(READ "${path}" code)
  string(FIND "${code}" "${signature}(" start)
  if(start LESS 0)
    message(FATAL_ERROR "Missing ${signature} in ${path}")
  endif()
  string(SUBSTRING "${code}" 0 ${start} prefix)
  string(REGEX MATCHALL "
" breaks "${prefix}")
  list(LENGTH breaks line)
  math(EXPR line "${line}+1")
  string(SUBSTRING "${code}" ${start} -1 body)
  string(FIND "${body}" "
}" end)
  if(end LESS 0)
    message(FATAL_ERROR "Missing end of ${signature}")
  endif()
  math(EXPR length "${end}+2")
  string(SUBSTRING "${body}" 0 ${length} body)
  string(ASCII 34 quote)
  set(output "${output}#line ${line} ${quote}${path}${quote}
${body}
" PARENT_SCOPE)
endfunction()
extract(math_vector "void interp_v3_v3v3")
extract(math_geom "bool isect_tri_tri_v3_ex")
extract(math_geom "bool isect_ray_tri_v3")
extract(math_geom "void closest_on_tri_to_point_v3")
extract(math_geom "bool isect_line_plane_v3")
extract(math_geom "float closest_to_ray_v3")
extract(math_geom "float closest_to_line_v3")
extract(math_geom "float closest_to_line_segment_v3")
extract(math_geom "bool isect_ray_aabb_v3_simple")
file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/Intersection.cc" CONTENT "${output}}
" @ONLY)
set(output "// SPDX-FileCopyrightText: 2005 Blender Authors
// SPDX-License-Identifier: GPL-2.0-or-later
#include <BLI_math_vector.h>
#include <BLI_utildefines.h>
#define BEND_EPS 0.000001f
namespace blender {
")
foreach(fn axis_limit simpleDeform_taper simpleDeform_stretch simpleDeform_twist simpleDeform_bend)
  extract(MOD_simpledeform "static void ${fn}")
endforeach()
file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/Deform.inl" CONTENT "${output}}
#undef BEND_EPS
" @ONLY)
