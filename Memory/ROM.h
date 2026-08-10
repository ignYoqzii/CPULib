#pragma once

#include "Bus/BusDevice.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace CPULib::Memory {
    /**
     * @class ROM
     * @brief Read-only program storage.
     *
     * The host can load bytes into ROM before execution. Bus writes are
     * ignored to preserve read-only behavior.
     */
    class ROM final : public Bus::BusDevice {
    public:
        /** @brief Required ROM base in the CPU's global address space. */
        static constexpr uint16_t REQUIRED_BASE_ADDRESS = 0x0000;

        /**
         * @brief Creates zero-initialized ROM.
         * @param size ROM capacity in bytes.
         */
        explicit ROM(std::size_t size);

        /**
         * @brief Returns the global address at which ROM must be mapped.
         * @return Always 0x0000.
         */
        [[nodiscard]] std::optional<uint16_t> getRequiredBaseAddress() const noexcept override;

        /**
         * @brief Reads a byte at a local ROM offset.
         * @param offset Zero-based offset within ROM.
         * @return The stored byte.
         * @pre offset must be less than getSize().
         */
        [[nodiscard]] uint8_t read8(std::size_t offset) const override;

        /**
         * @brief Ignores a write because ROM is read-only.
         * @param offset Zero-based offset within ROM.
         * @param value Ignored value.
         */
        void write8(std::size_t offset, uint8_t value) override;

        /**
         * @brief Returns the ROM capacity.
         * @return Size in bytes.
         */
        [[nodiscard]] std::size_t getSize() const noexcept override;

        /**
         * @brief Loads bytes from the beginning of ROM.
         * @param data Program bytes to load.
         *
         * Input beyond the ROM capacity is ignored.
         */
        void load(std::span<const uint8_t> data);

    private:
        std::vector<uint8_t> m_data; ///< ROM contents.
    };
}
