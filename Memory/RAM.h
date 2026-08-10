#pragma once

#include "Bus/BusDevice.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace CPULib::Memory {
    /**
     * @class RAM
     * @brief Read/write data storage.
     */
    class RAM final : public Bus::BusDevice {
    public:
        /**
         * @brief Creates zero-initialized RAM.
         * @param size RAM capacity in bytes.
         */
        explicit RAM(std::size_t size);

        /**
         * @brief Reads a byte at a local RAM offset.
         * @param offset Zero-based offset within RAM.
         * @return The stored byte.
         * @pre offset must be less than getSize().
         */
        [[nodiscard]] uint8_t read8(std::size_t offset) const override;

        /**
         * @brief Writes a byte at a local RAM offset.
         * @param offset Zero-based offset within RAM.
         * @param value Value to store.
         * @pre offset must be less than getSize().
         */
        void write8(std::size_t offset, uint8_t value) override;

        /**
         * @brief Returns the RAM capacity.
         * @return Size in bytes.
         */
        [[nodiscard]] std::size_t getSize() const noexcept override;

        /**
         * @brief Loads bytes from the beginning of RAM.
         * @param data Bytes to load.
         *
         * Input beyond the RAM capacity is ignored.
         */
        void load(std::span<const uint8_t> data);

    private:
        std::vector<uint8_t> m_data; ///< RAM contents.
    };
}
