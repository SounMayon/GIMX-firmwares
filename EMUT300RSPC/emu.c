/*
 Copyright (c) 2026
 License: GPLv3
 */

#include "../adapter_common.c"

/* Réponse à bRequest = 86 (0x56) : version firmware T300RS = 34 (0x22) */
static const uint8_t PROGMEM fw_version_buf[8] = {
    0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* Réponse à bRequest = 73 (0x49) : type = 0x0049, attachment = 0x06 (T300RS base), model = 0x02 */
static const uint8_t PROGMEM attachment_buf[16] = {
    0x49, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x02,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

static const uint8_t PROGMEM feature_buf[64] = { 0x00 };

void EVENT_USB_Device_ControlRequest(void)
{
    static uint8_t buffer[MAX_CONTROL_TRANSFER_SIZE];

    switch (USB_ControlRequest.bRequest)
    {
    case REQ_SetIdle:
        if (USB_ControlRequest.bmRequestType == (REQDIR_HOSTTODEVICE | REQTYPE_CLASS | REQREC_INTERFACE))
        {
            Endpoint_ClearSETUP();
            Endpoint_Read_Control_Stream_LE(buffer, USB_ControlRequest.wLength);
            Endpoint_ClearIN();
        }
        break;
    case REQ_GetReport:
        if (USB_ControlRequest.bmRequestType == (REQDIR_DEVICETOHOST | REQTYPE_CLASS | REQREC_INTERFACE))
        {
            uint8_t reportType = USB_ControlRequest.wValue >> 8;
            if (reportType == REPORT_TYPE_FEATURE)
            {
                uint16_t len = USB_ControlRequest.wLength < sizeof(feature_buf)
                    ? USB_ControlRequest.wLength
                    : sizeof(feature_buf);
                Endpoint_ClearSETUP();
                Endpoint_Write_Control_PStream_LE(feature_buf, len);
                Endpoint_ClearOUT();
            }
        }
        break;
    case REQ_SetReport:
        if (USB_ControlRequest.bmRequestType == (REQDIR_HOSTTODEVICE | REQTYPE_CLASS | REQREC_INTERFACE))
        {
            if (USB_ControlRequest.wLength > sizeof(buffer))
            {
                Endpoint_StallTransaction();
                break;
            }
            Endpoint_ClearSETUP();
            Endpoint_Read_Control_Stream_LE(buffer, USB_ControlRequest.wLength);
            Endpoint_ClearIN();
        }
        break;
    default:
        if ((USB_ControlRequest.bmRequestType & REQTYPE_VENDOR) == REQTYPE_VENDOR)
        {
            if (USB_ControlRequest.bmRequestType & REQDIR_DEVICETOHOST)
            {
                if (USB_ControlRequest.bRequest == 86)
                {
                    uint16_t len = USB_ControlRequest.wLength < sizeof(fw_version_buf)
                        ? USB_ControlRequest.wLength
                        : sizeof(fw_version_buf);
                    Endpoint_ClearSETUP();
                    Endpoint_Write_Control_PStream_LE(fw_version_buf, len);
                    Endpoint_ClearOUT();
                }
                else if (USB_ControlRequest.bRequest == 73)
                {
                    uint16_t len = USB_ControlRequest.wLength < sizeof(attachment_buf)
                        ? USB_ControlRequest.wLength
                        : sizeof(attachment_buf);
                    Endpoint_ClearSETUP();
                    Endpoint_Write_Control_PStream_LE(attachment_buf, len);
                    Endpoint_ClearOUT();
                }
                else
                {
                    uint16_t len = USB_ControlRequest.wLength < sizeof(feature_buf)
                        ? USB_ControlRequest.wLength
                        : sizeof(feature_buf);
                    Endpoint_ClearSETUP();
                    Endpoint_Write_Control_PStream_LE(feature_buf, len);
                    Endpoint_ClearOUT();
                }
            }
            else
            {
                if (USB_ControlRequest.wLength <= sizeof(buffer))
                {
                    Endpoint_ClearSETUP();
                    Endpoint_Read_Control_Stream_LE(buffer, USB_ControlRequest.wLength);
                    Endpoint_ClearIN();
                }
            }
        }
        break;
    }
}
