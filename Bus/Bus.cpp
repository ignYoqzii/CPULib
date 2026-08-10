#include "Bus/Bus.h"
#include "Exceptions/BusFault.h"

#include <cstddef>
#include <format>
#include <limits>
#include <stdexcept>

namespace CPULib::Bus {
    uint16_t Bus::mapDevice(BusDevice& device) {
        if (const auto requiredBase = device.getRequiredBaseAddress()) {
            mapDevice(*requiredBase, device);
            return *requiredBase;
        }

        uint32_t nextAddress = 0;

        for (const auto& mapping : m_mappings) {
            if (mapping.end > nextAddress) {
                nextAddress = mapping.end;
            }
        }

        if (nextAddress > std::numeric_limits<uint16_t>::max()) {
            throw std::out_of_range("No address space remains for another bus device");
        }

        const auto start = static_cast<uint16_t>(nextAddress);
        mapDevice(start, device);
        return start;
    }

    void Bus::mapDevice(const uint16_t start, BusDevice& device) {
        // If a device requires a global base address, make sure that contract is respected.
        if (const auto requiredBase = device.getRequiredBaseAddress();
            requiredBase && start != *requiredBase) {
            throw std::invalid_argument("Device must be mapped at its required base address");
        }

        constexpr uint32_t addressSpaceSize =
            static_cast<uint32_t>(std::numeric_limits<uint16_t>::max()) + 1;

        const std::size_t deviceSize = device.getSize();
        if (deviceSize == 0) {
            throw std::invalid_argument("Cannot map an empty bus device");
        }

        const uint32_t mappingStart = start;
        if (deviceSize > addressSpaceSize - mappingStart) {
            throw std::out_of_range("Bus device exceeds the 16-bit address space");
        }

        const uint32_t mappingEnd =
            mappingStart + static_cast<uint32_t>(deviceSize);

        for (const auto& mapping : m_mappings) {
            if (mappingStart < mapping.end && mappingEnd > mapping.start) {
                throw std::invalid_argument("Bus device mapping overlaps an existing device");
            }
        }

        m_mappings.push_back({
            .start = mappingStart,
            .end = mappingEnd,
            .device = device
        });
    }

    uint8_t Bus::read8(const uint16_t address) const {
        const DeviceMapping* mapping = findMapping(address);
        if (mapping == nullptr) {
            throw Exceptions::BusFault(
                std::format("No device mapped at address 0x{:04X}.", address)
            );
        }

        const auto offset = static_cast<std::size_t>(address - mapping->start);
        return mapping->device.get().read8(offset);
    }

    uint16_t Bus::read16(const uint16_t address) const {
        const DeviceMapping* mapping = findMapping(address);

        if (mapping == nullptr) {
            throw Exceptions::BusFault(
                std::format(
                    "16-bit read attempted at unmapped address 0x{:04X}.",
                    address
                )
            );
        }

        const uint32_t highAddress =
            static_cast<uint32_t>(address) + 1;

        if (highAddress >= mapping->end) {
            throw Exceptions::BusFault(
                std::format(
                    "16-bit read at 0x{:04X} crosses a device boundary.",
                    address
                )
            );
        }

        const auto offset = static_cast<std::size_t>(address - mapping->start);

        const BusDevice& device = mapping->device.get();

        const uint8_t low = device.read8(offset);
        const uint8_t high = device.read8(offset + 1);

        return static_cast<uint16_t>(
            low | (static_cast<uint16_t>(high) << 8)
        );
    }

    void Bus::write8(const uint16_t address, const uint8_t value) const {
        const DeviceMapping* mapping = findMapping(address);
        if (mapping == nullptr) {
            throw Exceptions::BusFault(
                std::format(
                    "8-bit write attempted at unmapped address 0x{:04X}.",
                    address
                )
            );
        }

        const auto offset = static_cast<std::size_t>(address - mapping->start);
        mapping->device.get().write8(offset, value);
    }

    void Bus::write16(const uint16_t address, const uint16_t value) const {
        const DeviceMapping* mapping = findMapping(address);

        if (mapping == nullptr) {
            throw Exceptions::BusFault(
                std::format(
                    "16-bit write attempted at unmapped address 0x{:04X}.",
                    address
                )
            );
        }

        const uint32_t highAddress =
            static_cast<uint32_t>(address) + 1;

        if (highAddress >= mapping->end) {
            throw Exceptions::BusFault(
                std::format(
                    "16-bit write at 0x{:04X} crosses a device boundary.",
                    address
                )
            );
        }

        const auto offset = static_cast<std::size_t>(address - mapping->start);

        BusDevice& device = mapping->device.get();

        device.write8(
            offset,
            static_cast<uint8_t>(value & 0x00FF)
        );

        device.write8(
            offset + 1,
            static_cast<uint8_t>((value >> 8) & 0x00FF)
        );
    }

    const Bus::DeviceMapping* Bus::findMapping(const uint16_t address) const {
        for (const auto& mapping : m_mappings) {
            if (address >= mapping.start && address < mapping.end) {
                return &mapping;
            }
        }

        return nullptr;
    }
}
