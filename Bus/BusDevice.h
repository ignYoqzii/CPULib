#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace CPULib::Bus {
    /**
     * @class BusDevice
     * @brief Interface implemented by byte-addressable bus devices.
     *
     * For a device to be correctly mapped on the bus used by the CPU,
     * it must be derived from this base class.
     */
    class BusDevice {
    public:
        /** @brief Enables safe destruction through the interface. */
        virtual ~BusDevice() = default;

        /**
         * @brief Returns a required global bus base address, when one exists.
         * @return The required base address, or no value when the device can be
         *         mapped anywhere.
         */
        [[nodiscard]] virtual std::optional<uint16_t> getRequiredBaseAddress() const noexcept {
            return std::nullopt;
        }

        /**
         * @brief Returns the device's addressable capacity.
         * @return Size in bytes.
         */
        [[nodiscard]] virtual std::size_t getSize() const noexcept = 0;

        /**
         * @brief Reads a byte at a device-local offset.
         * @param offset Zero-based offset within the device.
         * @return The stored byte.
         */
        [[nodiscard]] virtual uint8_t read8(std::size_t offset) const = 0;

        /**
         * @brief Writes a byte at a device-local offset.
         * @param offset Zero-based offset within the device.
         * @param value Value to write.
         */
        virtual void write8(std::size_t offset, uint8_t value) = 0;
    };
}
