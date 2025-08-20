#include <iostream>
#include <cstring>
#include <cstdint>
#include <memory.h>

#include "stack_allocator.hpp"

using namespace stel;

int main() {

	constexpr const std::size_t alignment = 32;
	
	stack_allocator<256,alignment> allocator;
	
	auto show = [](const char* label, void* p, std::size_t align) {
        auto addr = reinterpret_cast<std::uintptr_t>(p);
        std::printf("%s align %zu -> ptr=%p  addr=0x%zx  (addr %% %zu)=%zu  %s\n",
                    label, align, p, static_cast<size_t>(addr),
                    align, static_cast<size_t>(addr % align),
                    (addr % align == 0 ? "aligned" : "NOT aligned"));
    };
	

    // Request a few allocations with different alignments
    void* a8  = allocator.allocate(13);    
    show("alloc 13", a8, alignment);
    assert(a8 && is_aligned(a8, alignment));

    void* a16 = allocator.allocate(5);    
    show("alloc 5", a16, alignment);
    assert(a16 && is_aligned(a16, alignment));

    void* a32 = allocator.allocate(32);   
    show("alloc 32", a32, alignment);
    assert(a32 && is_aligned(a32, alignment));

    // Try to “stress” the space a bit to see failures as well
    void* a64 = allocator.allocate(200);  // likely to fail in a 256B arena
    if (!a64) {
        std::puts("alloc 200, align 64 -> nullptr (not enough space/alignment padding)");
    } else {
        show("alloc 200", a64, alignment);
        assert(is_aligned(a64, alignment));
    }


    return 0;
}
