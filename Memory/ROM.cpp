#include "Memory/ROM.h"

#include <algorithm>

namespace CPULib::Memory {
    ROM::ROM(const std::size_t size) : m_data(size, 0x00) {}

    std::optional<uint16_t> ROM::getRequiredBaseAddress() const noexcept {
        return REQUIRED_BASE_ADDRESS;
    }

    uint8_t ROM::read8(const std::size_t offset) const {
        return m_data[offset];
    }

    void ROM::write8(const std::size_t, const uint8_t) {}

    std::size_t ROM::getSize() const noexcept {
        return m_data.size();
    }

    void ROM::load(const std::span<const uint8_t> data) {
        const std::size_t count = std::min(data.size(), m_data.size());
        std::copy_n(data.begin(), count, m_data.begin());
    }
}
