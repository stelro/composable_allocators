#pragma once

#include <cassert>
#include <stddef.h>

namespace stel {

inline std::size_t round_to_alignment(std::size_t n, std::size_t basis) {
	return n + ((n % basis == 0) ? 0 : (basis - n % basis));
}

// Round to alignment only if the basis is power of 2
inline std::size_t round_to_alignment_pow2(std::size_t n, std::size_t basis) {
	assert((basis & (basis - 1)) == 0 && "Basis expected to be Power of 2");
	return (n + basis - 1) & ~(basis - 1);
}

}
