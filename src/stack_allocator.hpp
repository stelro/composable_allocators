#pragma once 

#include <cstddef>
#include <cstdint>

#include "detail/alignment.hpp"

namespace stel {

inline bool is_aligned(const void* p, std::size_t align) {
	auto addr = reinterpret_cast<std::uintptr_t>(p);
	return (addr % align) == 0;
}

template <typename std::size_t Size, std::size_t Alignment>
class stack_allocator {
public:

	stack_allocator() 
		: sp_(buffer_) { }
	
	stack_allocator(const stack_allocator&) = delete;
	stack_allocator& operator =(const stack_allocator&) = delete;
	stack_allocator(stack_allocator&&) = delete;
	stack_allocator& operator =(stack_allocator&&) = delete;

	void* allocate(std::size_t size) {
		std::size_t aligned_offset = round_to_alignment_pow2(size, Alignment);
		if (aligned_offset + sp_ > buffer_ + max_size_) {
			return nullptr; // out of space
		}

		auto *result = sp_;
		sp_ += aligned_offset;
		return result;
	}

	// Returns true if provided address was allocated previously with this allocator
	bool owns(void *ptr) {
		return ptr && (ptr >= buffer_ && ptr < buffer_ + max_size_);
	}

private:

	alignas(Alignment) unsigned char buffer_[Size];
	unsigned char *sp_;

	std::size_t max_size_ {Size};
};

} // namespace stel

