/*
 Copyright (c) 2026
 License: GPLv3
 */

#include <avr/pgmspace.h>
#include "LUFA/Drivers/USB/USB.h"
#include "Config/AdapterConfig.h"

#define DTYPE_HID    0x21
#define DTYPE_Report 0x22

const uint8_t PROGMEM Report[] = {
    0x05, 0x01, /* Usage page (Generic Desktop) */
    0x09, 0x04, /* Usage (Joystick) */
    0xa1, 0x01, /* Collection (Application) */
    0x09, 0x01, /* Usage (Pointer) */
    0xa1, 0x00, /* Collection (Physical) */
    0x85, 0x07, /* Report ID (7) */
    0x09, 0x30, /* Usage (X) */
    0x15, 0x00, /* Logical minimum (0) */
    0x27, 0xff, 0xff, 0x00, 0x00, /* Logical maximum (65535) */
    0x35, 0x00, /* Physical minimum (0) */
    0x47, 0xff, 0xff, 0x00, 0x00, /* Physical maximum (65535) */
    0x75, 0x10, /* Report size (16) */
    0x95, 0x01, /* Report count (1) */
    0x81, 0x02, /* Input (Variable, Absolute) */
    0x09, 0x35, /* Usage (Rz) (Brake) */
    0x26, 0xff, 0x03, /* Logical maximum (1023) */
    0x46, 0xff, 0x03, /* Physical maximum (1023) */
    0x81, 0x02, /* Input (Variable, Absolute) */
    0x09, 0x32, /* Usage (Z) (Gas) */
    0x81, 0x02, /* Input (Variable, Absolute) */
    0x09, 0x31, /* Usage (Y) (Clutch) */
    0x81, 0x02, /* Input (Variable, Absolute) */
    0x81, 0x03, /* Input (Variable, Absolute, Constant) */
    0x05, 0x09, /* Usage page (Button) */
    0x19, 0x01, /* Usage minimum (1) */
    0x29, 0x0d, /* Usage maximum (13) */
    0x25, 0x01, /* Logical maximum (1) */
    0x45, 0x01, /* Physical maximum (1) */
    0x75, 0x01, /* Report size (1) */
    0x95, 0x0d, /* Report count (13) */
    0x81, 0x02, /* Input (Variable, Absolute) */
    0x75, 0x0b, /* Report size (13) */
    0x95, 0x01, /* Report count (1) */
    0x81, 0x03, /* Input (Variable, Absolute, Constant) */
    0x05, 0x01, /* Usage page (Generic Desktop) */
    0x09, 0x39, /* Usage (Hat Switch) */
    0x25, 0x07, /* Logical maximum (7) */
    0x46, 0x3b, 0x01, /* Physical maximum (315) */
    0x55, 0x00, /* Unit exponent (0) */
    0x65, 0x14, /* Unit (Eng Rot, Angular Pos) */
    0x75, 0x04, /* Report size (4) */
    0x81, 0x42, /* Input (Variable, Absolute, NullState) */
    0x65, 0x00, /* Unit (None) */
    0x81, 0x03, /* Input (Variable, Absolute, Constant) */
    0x85, 0x60, /* Report ID (96) */
    0x06, 0x00, 0xff, /* Usage page (Vendor 1) */
    0x09, 0x60, /* Usage (96) */
    0x75, 0x08, /* Report size (8) */
    0x95, 0x3f, /* Report count (63) */
    0x26, 0xff, 0x7f, /* Logical maximum (32767) */
    0x15, 0x00, /* Logical minimum (0) */
    0x46, 0xff, 0x7f, /* Physical maximum (32767) */
    0x36, 0x00, 0x80, /* Physical minimum (-32768) */
    0x91, 0x02, /* Output (Variable, Absolute) */
    0x85, 0x02, /* Report ID (2) */
    0x09, 0x02, /* Usage (2) */
    0x81, 0x02, /* Input (Variable, Absolute) */
    0x09, 0x14, /* Usage (20) */
    0x85, 0x14, /* Report ID (20) */
    0x81, 0x02, /* Input (Variable, Absolute) */
    0xc0, /* End collection */
    0xc0  /* End collection */
};

const USB_Descriptor_Device_t PROGMEM DeviceDescriptor = {
    .Header = { .Size = sizeof(DeviceDescriptor), .Type = DTYPE_Device },
    .USBSpecification = VERSION_BCD(02.00),
    .Class = 0x00,
    .SubClass = 0x00,
    .Protocol = 0x00,
    .Endpoint0Size = FIXED_CONTROL_ENDPOINT_SIZE,
    .VendorID = 0x044F,
    .ProductID = 0xB66E,
    .ReleaseNumber = 0x0100,
    .ManufacturerStrIndex = 0x01,
    .ProductStrIndex = 0x02,
    .SerialNumStrIndex = NO_DESCRIPTOR,
    .NumberOfConfigurations = FIXED_NUM_CONFIGURATIONS
};

const struct {
    USB_Descriptor_Configuration_Header_t Config;
    USB_Descriptor_Interface_t Interface;
    USB_HID_Descriptor_HID_t HID;
    USB_Descriptor_Endpoint_t InEndpoint;
    USB_Descriptor_Endpoint_t OutEndpoint;
} PROGMEM ConfigurationDescriptor = {
    .Config = {
        .Header = { .Size = sizeof(ConfigurationDescriptor.Config), .Type = DTYPE_Configuration },
        .TotalConfigurationSize = sizeof(ConfigurationDescriptor),
        .TotalInterfaces = 1,
        .ConfigurationNumber = 1,
        .ConfigurationStrIndex = NO_DESCRIPTOR,
        .ConfigAttributes = USB_CONFIG_ATTR_RESERVED,
        .MaxPowerConsumption = USB_CONFIG_POWER_MA(100)
    },
    .Interface = {
        .Header = { .Size = sizeof(ConfigurationDescriptor.Interface), .Type = DTYPE_Interface },
        .InterfaceNumber = 0x00,
        .AlternateSetting = 0x00,
        .TotalEndpoints = 2,
        .Class = 0x03,
        .SubClass = 0x00,
        .Protocol = 0x00,
        .InterfaceStrIndex = NO_DESCRIPTOR
    },
    .HID = {
        .Header = { .Size = sizeof(ConfigurationDescriptor.HID), .Type = DTYPE_HID },
        .HIDSpec = 0x0111,
        .CountryCode = 0x00,
        .TotalReportDescriptors = 1,
        .HIDReportType = DTYPE_Report,
        .HIDReportLength = sizeof(Report)
    },
    .InEndpoint = {
        .Header = { .Size = sizeof(ConfigurationDescriptor.InEndpoint), .Type = DTYPE_Endpoint },
        .EndpointAddress = ADAPTER_IN_NUM,
        .Attributes = (EP_TYPE_INTERRUPT | ENDPOINT_ATTR_NO_SYNC | ENDPOINT_USAGE_DATA),
        .EndpointSize = ADAPTER_IN_SIZE,
        .PollingIntervalMS = ADAPTER_IN_INTERVAL
    },
    .OutEndpoint = {
        .Header = { .Size = sizeof(ConfigurationDescriptor.OutEndpoint), .Type = DTYPE_Endpoint },
        .EndpointAddress = ADAPTER_OUT_NUM,
        .Attributes = (EP_TYPE_INTERRUPT | ENDPOINT_ATTR_NO_SYNC | ENDPOINT_USAGE_DATA),
        .EndpointSize = ADAPTER_OUT_SIZE,
        .PollingIntervalMS = ADAPTER_OUT_INTERVAL
    }
};

const USB_Descriptor_String_t PROGMEM LanguageString = {
    .Header = { .Size = USB_STRING_LEN(1), .Type = DTYPE_String },
    .UnicodeString = { LANGUAGE_ID_ENG }
};

const USB_Descriptor_String_t PROGMEM ManufacturerString = {
    .Header = { .Size = USB_STRING_LEN(12), .Type = DTYPE_String },
    .UnicodeString = L"Thrustmaster"
};

const USB_Descriptor_String_t PROGMEM ProductString = {
    .Header = { .Size = USB_STRING_LEN(29), .Type = DTYPE_String },
    .UnicodeString = L"Thrustmaster Racing Wheel FFB"
};

uint16_t CALLBACK_USB_GetDescriptor(const uint16_t wValue, const uint8_t wIndex, const void **const DescriptorAddress) {
    (void)wIndex;
    const uint8_t DescriptorType = (wValue >> 8);
    const uint8_t DescriptorNumber = (wValue & 0xFF);

    void *Address = NULL;
    uint16_t Size = NO_DESCRIPTOR;

    switch (DescriptorType) {
    case DTYPE_Device:
        Address = (void*) &DeviceDescriptor;
        Size = sizeof(DeviceDescriptor);
        break;
    case DTYPE_Configuration:
        Address = (void*) &ConfigurationDescriptor;
        Size = sizeof(ConfigurationDescriptor);
        break;
    case DTYPE_String:
        switch (DescriptorNumber) {
        case 0x00:
            Address = (void*) &LanguageString;
            Size = pgm_read_byte(&LanguageString.Header.Size);
            break;
        case 0x01:
            Address = (void*) &ManufacturerString;
            Size = pgm_read_byte(&ManufacturerString.Header.Size);
            break;
        case 0x02:
            Address = (void*) &ProductString;
            Size = pgm_read_byte(&ProductString.Header.Size);
            break;
        }
        break;
    case DTYPE_HID:
        Address = (void*) &ConfigurationDescriptor.HID;
        Size = sizeof(ConfigurationDescriptor.HID);
        break;
    case DTYPE_Report:
        Address = (void*) &Report;
        Size = sizeof(Report);
        break;
    }

    *DescriptorAddress = Address;
    return Size;
}
