#include "Memory/RAM.h"

#include <algorithm>

namespace CPULib::Memory {
    RAM::RAM(const std::size_t size) : m_data(size, 0x00) {}

    uint8_t RAM::read8(const std::size_t offset) const {
        return m_data[offset];
    }

    void RAM::write8(const std::size_t offset, const uint8_t value) {
        m_data[offset] = value;
    }

    std::size_t RAM::getSize() const noexcept {
        return m_data.size();
    }

    void RAM::load(const std::span<const uint8_t> data) {
        const std::size_t count = std::min(data.size(), m_data.size());
        std::copy_n(data.begin(), count, m_data.begin());
    }
}
