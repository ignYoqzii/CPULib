#pragma once

#include "BusDevice.h"

#include <cstdint>
#include <functional>
#include <vector>

namespace CPULib::Bus {
    /**
     * @class Bus
     * @brief Routes the CPU's unified address space to machine components.
     *
     * Devices are registered with explicit, non-overlapping base addresses.
     * The bus does not own mapped devices; they must outlive it.
     */
    class Bus {
    public:
        /** @brief Creates a bus with no mapped devices. */
        Bus() = default;

        /**
         * @brief Maps a device at its required base address, or immediately
         *        after all existing mappings when it has no requirement.
         * @param device Device to map; must outlive the bus.
         * @return The assigned base address.
         * @throws std::invalid_argument If the device is empty or its required
         *         address overlaps another mapping.
         * @throws std::out_of_range If the device does not fit in the remaining address space.
         */
        uint16_t mapDevice(BusDevice& device);

        /**
         * @brief Maps a device into the unified address space.
         * @param start Inclusive base address of the device.
         * @param device Device to map; must outlive the bus.
         * @throws std::invalid_argument If the device is empty, overlaps
         *         another mapping, or is not placed at its required address.
         * @throws std::out_of_range If the device does not fit in the 16-bit address space.
         */
        void mapDevice(uint16_t start, BusDevice& device);

        /**
         * @brief Reads one byte from the unified address space.
         * @param address Address to read.
         * @return The mapped byte.
         * @throws Exceptions::BusFault If the address is unmapped.
         */
        [[nodiscard]] uint8_t read8(uint16_t address) const;

        /**
         * @brief Reads a little-endian 16-bit value.
         * @param address Address of the low byte.
         * @return The assembled 16-bit value.
         * @throws Exceptions::BusFault If the starting address is unmapped or
         *         the access crosses a device boundary.
         */
        [[nodiscard]] uint16_t read16(uint16_t address) const;

        /**
         * @brief Writes one byte to a mapped device.
         * @param address Address to write.
         * @param value Value to store.
         * @throws Exceptions::BusFault If the address is unmapped.
         *
         * Individual devices define their own behavior for mapped writes.
         */
        void write8(uint16_t address, uint8_t value) const;

        /**
         * @brief Writes a little-endian 16-bit value to mapped devices.
         * @param address Address of the low byte.
         * @param value Value to store.
         * @throws Exceptions::BusFault If the starting address is unmapped or
         *         the access crosses a device boundary.
         */
        void write16(uint16_t address, uint16_t value) const;

    private:
        /**
         * @struct DeviceMapping
         * @brief Associates an address range with a bus device.
         */
        struct DeviceMapping {
            uint32_t start; ///< Inclusive start address.
            uint32_t end;   ///< Exclusive end address.
            std::reference_wrapper<BusDevice> device; ///< Mapped device.
        };

        /**
         * @brief Finds the device mapping containing an address.
         * @param address Address to locate.
         * @return The mapping, or nullptr when the address is unmapped.
         */
        [[nodiscard]] const DeviceMapping* findMapping(uint16_t address) const;

        std::vector<DeviceMapping> m_mappings; ///< Registered device mappings.
    };
}
