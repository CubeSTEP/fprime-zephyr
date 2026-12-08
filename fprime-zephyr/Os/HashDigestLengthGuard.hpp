// ======================================================================
// \title  fprime-zephyr/Os/HashDigestLengthGuard.hpp
// \brief  Keeps a vendor HAL macro from hiding F Prime's HASH_DIGEST_LENGTH
//
// Force-included (-include) ahead of every C++ translation unit of a Zephyr
// build by cmake/platform/Zephyr.cmake. It is never given to C sources.
//
// Why: F Prime sizes its hash buffers with the object-like macro
// HASH_DIGEST_LENGTH, which Utils/Hash/Crc32/Crc32.hpp defines only under
// `#ifndef HASH_DIGEST_LENGTH`. ST's STM32Cube HAL defines a function-like
// macro of the same name, `HASH_DIGEST_LENGTH()`, in stm32<family>_hal_hash.h
// on parts with a HASH peripheral (e.g. STM32H753). Zephyr's <soc.h> pulls the
// whole HAL into any translation unit that includes a Zephyr header, so
// whichever header comes first wins: either F Prime skips its own definition
// and `U8 m_bufferData[HASH_DIGEST_LENGTH]` no longer compiles, or the HAL
// redefines F Prime's macro.
//
// What: pre-define the include guard of the HAL's hash header, so that header
// is empty in C++ translation units and the vendor macro never exists there.
// Nothing else is hidden and no header is pulled in early (including <soc.h>
// here instead would expose every peripheral macro, such as CRC, to F Prime
// code that never included it). The price: C++ code in this build cannot use
// the STM32 HAL HASH API (HAL_HASH_*, HASH_HandleTypeDef); C code is
// unaffected. The guard names are those of the STM32Cube packages that define
// HASH_DIGEST_LENGTH(); a family not listed here needs its guard added.
// ======================================================================
#ifndef FPRIME_ZEPHYR_OS_HASH_DIGEST_LENGTH_GUARD_HPP
#define FPRIME_ZEPHYR_OS_HASH_DIGEST_LENGTH_GUARD_HPP

// CONFIG_* comes from Zephyr's autoconf.h (-imacros, processed before -include).
// A no-op on every other SoC family.
#if defined(CONFIG_SOC_FAMILY_STM32)
#define STM32F2xx_HAL_HASH_H
#define STM32F4xx_HAL_HASH_H
#define STM32F7xx_HAL_HASH_H
#define STM32H5xx_HAL_HASH_H
#define STM32H7xx_HAL_HASH_H
#define STM32H7RSxx_HAL_HASH_H
#define STM32L4xx_HAL_HASH_H
#define STM32L5xx_HAL_HASH_H
#define STM32MP1xx_HAL_HASH_H
#define STM32MP13xx_HAL_HASH_H
#define STM32MP2xx_HAL_HASH_H
#define STM32N6xx_HAL_HASH_H
#define STM32U3xx_HAL_HASH_H
#define STM32U5xx_HAL_HASH_H
#define STM32WBAxx_HAL_HASH_H
#endif

#endif  // FPRIME_ZEPHYR_OS_HASH_DIGEST_LENGTH_GUARD_HPP
