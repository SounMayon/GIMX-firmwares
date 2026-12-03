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

static inline void send_progmem_control_in(const void *src, uint16_t src_len)
{
	uint16_t len = USB_ControlRequest.wLength < src_len	? USB_ControlRequest.wLength	: src_len;	Endpoint_ClearSETUP();
	if (len > 0)
	{
		Endpoint_Write_Control_PStream_LE(src, len);
	}
	Endpoint_ClearOUT();
}

void EVENT_USB_Device_ControlRequest(void)
{
    switch (USB_ControlRequest.bRequest)
    {
    case REQ_SetIdle:
        if (USB_ControlRequest.bmRequestType == (REQDIR_HOSTTODEVICE | REQTYPE_CLASS | REQREC_INTERFACE))
        {
			if (USB_ControlRequest.wLength > sizeof(buf))
			{
			  Endpoint_StallTransaction();
			  break;
			}
			Endpoint_ClearSETUP();
			if (USB_ControlRequest.wLength > 0)
			{
			  Endpoint_Read_Control_Stream_LE(buf, USB_ControlRequest.wLength);
			}
			Endpoint_ClearIN();
        }
		else
		{
			Endpoint_StallTransaction();
		}
        break;
    case REQ_GetReport:
        if (USB_ControlRequest.bmRequestType == (REQDIR_DEVICETOHOST | REQTYPE_CLASS | REQREC_INTERFACE))
        {
            uint8_t reportType = USB_ControlRequest.wValue >> 8;
            if (reportType == REPORT_TYPE_FEATURE)
            {
				send_progmem_control_in(feature_buf, sizeof(feature_buf));
				break;
            }
        }
			Endpoint_StallTransaction();
        break;
    case REQ_SetReport:
        if (USB_ControlRequest.bmRequestType == (REQDIR_HOSTTODEVICE | REQTYPE_CLASS | REQREC_INTERFACE))
        {
            if (USB_ControlRequest.wLength > sizeof(buf))
            {
                Endpoint_StallTransaction();
                break;
            }
            Endpoint_ClearSETUP();
			if (USB_ControlRequest.wLength > 0)
			{
				Endpoint_Read_Control_Stream_LE(buf, USB_ControlRequest.wLength);
			}
            Endpoint_ClearIN();
        }
		else
		{
			Endpoint_StallTransaction();
		}
        break;
    default:
        if ((USB_ControlRequest.bmRequestType & REQTYPE_VENDOR) == REQTYPE_VENDOR)
        {
            if (USB_ControlRequest.bmRequestType & REQDIR_DEVICETOHOST)
            {
                if (USB_ControlRequest.bRequest == 86)
                {
                    send_progmem_control_in(fw_version_buf, sizeof(fw_version_buf));
                }
                else if (USB_ControlRequest.bRequest == 73)
                {
                    send_progmem_control_in(attachment_buf, sizeof(attachment_buf));
                }
                else
                {
                    send_progmem_control_in(feature_buf, sizeof(feature_buf));
                }
            }
            else
            {
                if (USB_ControlRequest.wLength > sizeof(buf))
                {
                    Endpoint_StallTransaction();
					break;
                }
				Endpoint_ClearSETUP();
				if (USB_ControlRequest.wLength > 0)
				{
					Endpoint_Read_Control_Stream_LE(buf, USB_ControlRequest.wLength);
				}
				Endpoint_ClearIN();
            }
        }
        break;
    }
}
