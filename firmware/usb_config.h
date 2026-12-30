#ifndef _USB_CONFIG_H
#define _USB_CONFIG_H

#include "funconfig.h"
#include "ch32fun.h"

#define EP_DAP_RECV 6
#define EP_DAP_SEND 7

#define FUSB_BUFFERS_NUMBER   8 // Number of EP buffers (one for EP0, one per each IN/OUT, two for double)
#define FUSB_EP1_MODE         USBFS_EP_MODE_TX // IN
#define FUSB_EP2_MODE         USBFS_EP_MODE_RX // OUT
#define FUSB_EP3_MODE         USBFS_EP_MODE_TX // IN
#define FUSB_EP5_MODE         USBFS_EP_MODE_TX // IN
#define FUSB_EP6_MODE         USBFS_EP_MODE_RX // OUT
#define FUSB_EP7_MODE         USBFS_EP_MODE_TX // IN

#define USB_EP_TX             5

#define FUSB_HID_INTERFACES   1
#define FUSB_CURSED_TURBO_DMA 0 // Hacky, but seems fine, shaves 2.5us off filling 64-byte buffers.
#define FUSB_HID_USER_REPORTS 1
#define FUSB_IO_PROFILE       0
#define FUSB_USE_HPE          FUNCONF_ENABLE_HPE
#define FUSB_USER_HANDLERS    1
#define FUSB_USE_DMA7_COPY    0
#define FUSB_VDD_5V           FUNCONF_USE_5V_VDD
#define FUSB_FROM_RAM         1

#include "usb_defines.h"

#define FUSB_USB_VID 0x1209
#define FUSB_USB_PID 0x570f
#define FUSB_USB_REV 0x0007
#define FUSB_STR_MANUFACTURER u"ch32fun"
#define FUSB_STR_PRODUCT      u"ch570 funprog"
#define FUSB_STR_SERIAL       u"007"
#define STR_INTERFACE         u"CMSIS-DAP"

//Taken from http://www.usbmadesimple.co.uk/ums_ms_desc_dev.htm
static const uint8_t device_descriptor[] = {
	18, //bLength - Length of this descriptor
	1,  //bDescriptorType - Type (Device)
	0x01, 0x02, //bcdUSB - The highest USB spec version this device supports (USB2.1)
	0xEF, //bDeviceClass - Device Class
	0x02, //bDeviceSubClass - Device Subclass (Subclass = 0 = "None")
	0x01, //bDeviceProtocol - Device Protocol  (00 = use config descriptor), 1: IAD
	64, //bMaxPacketSize - Max packet size for EP0
	(uint8_t)(FUSB_USB_VID), (uint8_t)(FUSB_USB_VID >> 8), //idVendor - ID Vendor
	(uint8_t)(FUSB_USB_PID), (uint8_t)(FUSB_USB_PID >> 8), //idProduct - ID Product
	(uint8_t)(FUSB_USB_REV), (uint8_t)(FUSB_USB_REV >> 8), //bcdDevice - Device Release Number
	1, //iManufacturer - Index of Manufacturer string
	2, //iProduct - Index of Product string
	3, //iSerialNumber - Index of Serial string
	1, //bNumConfigurations - Max number of configurations (if more then 1, you can switch between them)
};


static const uint8_t HIDAPIRepDesc[ ] =
{
	HID_USAGE_PAGE ( 0xff ), // Vendor-defined page.
	HID_USAGE      ( 0x00 ),
	HID_REPORT_SIZE ( 8 ),
	HID_COLLECTION( HID_COLLECTION_APPLICATION ),
		HID_REPORT_COUNT( 8 ),
		HID_USAGE( 0x01 ),
		HID_INPUT( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ),
		HID_REPORT_COUNT( 8 ),
		HID_USAGE( 0x01 ),
		HID_OUTPUT( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ),
		HID_COLLECTION ( HID_COLLECTION_LOGICAL ),
			HID_REPORT_COUNT   ( 7 ),
			HID_REPORT_ID      ( 0xaa )
			HID_USAGE          ( 0x01 ),
			HID_FEATURE        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ),
			HID_REPORT_COUNT   ( 127 ),
			HID_REPORT_ID      ( 0xac )
			HID_USAGE          ( 0x01 ),
			HID_FEATURE        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ),
			HID_REPORT_COUNT   ( 78 ),
			HID_REPORT_ID      ( 0xad )
			HID_USAGE          ( 0x01 ),
			HID_FEATURE        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ),
			HID_REPORT_COUNT_N ( 263, 2 ),
			HID_REPORT_ID      ( 0xae )
			HID_USAGE          ( 0x01 ),
			HID_FEATURE        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ),

			HID_REPORT_COUNT   ( 63 ), // For use with `hidapitester --vidpid 1209/D003 --open --read-feature 171`
			HID_REPORT_ID      ( 0xab )
			HID_USAGE          ( 0x01 ),	
			HID_FEATURE        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ) ,

			// for reboot or internal terminal.
			HID_REPORT_COUNT   ( 8 ),
			HID_REPORT_ID      ( 0xe2 )
			HID_USAGE          ( 0x01 ),	
			HID_FEATURE        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ) ,
			HID_REPORT_COUNT   ( 8 ),
			HID_REPORT_ID      ( 0xe1 )
			HID_USAGE          ( 0x01 ),	
			HID_FEATURE        ( HID_DATA | HID_VARIABLE | HID_ABSOLUTE ) ,
		HID_COLLECTION_END,
	HID_COLLECTION_END,
};

/* Configuration Descriptor Set */
static const uint8_t config_descriptor[ ] =
{
    /* Configuration Descriptor */
    0x09,       // bLength
    0x02,       // bDescriptorType
    0x7b, 0x00, // wTotalLength
    0x04,       // bNumInterfaces
    0x01,       // bConfigurationValue
    0x00,       // iConfiguration
    0xA0,       // bmAttributes: Bus Powered; Remote Wakeup
    0x32,       // MaxPower: 100mA

    0x08,       // bLength
    0x0B,       // bDescriptorType: Interface Association
    0x00,       // bFirstInterface
    0x02,       // bInterfaceCount
    0x02,       // bFunctionClass: CDC
    0x02,       // bFunctionSubClass: ACM
    0x01,       // bFunctionProtocol
    0x00,       // iFunction

    0x09,        // bLength
    0x04,        // bDescriptorType - Interface
    0x00,        // bInterfaceNumber - 0
    0x00,        // bAlternateSetting
    0x01,        // bNumEndpoints - 1
    0x02,        // bInterfaceClass - CDC
    0x02,        // bInterfaceSubClass - Abstract Control Model (Table 4 in CDC120.pdf)
    0x01,        // bInterfaceProtocol - AT Commands: V.250 etc (Table 5)
    0x00,        // iInterface (String Index)

    // Setting up CDC interface (Table 18)
    0x05,        // bLength
    0x24,        // bDescriptorType - CS_INTERFACE (Table 12)
    0x00,        // bDescriptorSubType - Header Functional Descriptor (Table 13)
    0x10, 0x01,  // bcdCDC - USB version - USB1.1
    // Call Management Functional Descriptor
    0x05,        // bLength
    0x24,        // bDescriptorType - CS_INTERFACE
    0x01,        // bDescriptorSubType - Call Management Functional Descriptor (Table 13)
    0x00,        // bmCapabilities: (Table 3 in PSTN120.pdf)
    // Bit 0 — Device handles call management itself:
    //  1 = device handles call management (e.g. call setup, termination, etc.)
    //  0 = host handles it
    // Bit 1 — Device can send/receive call management information over a Data Class interface:
    //  1 = can use the Data Class interface for call management
    //  0 = must use the Communication Class interface
    0x01,        // bDataInterface - Indicates that multiplexed commands are handled via data interface 01h (same value as used in the UNION Functional Descriptor)
    // Abstract Control Management Functional Descriptor
    0x04,        // bLength
    0x24,        // bDescriptorType - CS_INTERFACE
    0x02,        // bDescriptorSubType - Abstract Control Management Functional Descriptor (Table 13)
    0x02,        // bmCapabilities - Device supports the request combination of Set_Line_Coding, Set_Control_Line_State, Get_Line_Coding, and the notification Serial_State (Table 4 in PSTN120.pdf)
    // Union Descriptor Functional Descriptor
    0x05,        // bLength
    0x24,        // bDescriptorType - CS_INTERFACE
    0x06,        // bDescriptorSubType - Union Descriptor Functional Descriptor (Table 13)
    0x00,        // bControlInterface (Interface number of the control (Communications Class) interface)
    0x01,        // bSubordinateInterface0 (Interface number of the subordinate (Data Class) interface)
    // Setting up EP1 for CDC config interface
    0x07,        // bLength
    0x05,        // bDescriptorType (Endpoint)
    0x81,        // bEndpointAddress (IN/D2H)
    0x03,        // bmAttributes (Interrupt)
    0x40, 0x00,  // wMaxPacketSize 64
    0x01,        // bInterval 1 (unit depends on device speed)

    // Transmission interface with two bulk endpoints
    0x09,        // bLength
    0x04,        // bDescriptorType (Interface)
    0x01,        // bInterfaceNumber 1
    0x00,        // bAlternateSetting
    0x02,        // bNumEndpoints 2
    0x0A,        // bInterfaceClass
    0x00,        // bInterfaceSubClass
    0x00,        // bInterfaceProtocol - Transparent
    0x00,        // iInterface (String Index)
    // EP2 - device to host
    0x07,        // bLength
    0x05,        // bDescriptorType (Endpoint)
    0x02,        // bEndpointAddress (OUT/H2D)
    0x02,        // bmAttributes (Bulk)
    0x40, 0x00,  // wMaxPacketSize 64
    0x00,        // bInterval 0 (unit depends on device speed)
    // EP3 - host to device
    0x07,        // bLength
    0x05,        // bDescriptorType (Endpoint)
    0x83,        // bEndpointAddress (IN/D2H)
    0x02,        // bmAttributes (Bulk)
    0x40, 0x00,  // wMaxPacketSize 64
    0x00,        // bInterval 0 (unit depends on device speed)

    /* Interface Descriptor (HIDAPI) */
    0x09,                                                   // bLength
    0x04,                                                   // bDescriptorType
    0x02,                                                   // bInterfaceNumber
    0x00,                                                   // bAlternateSetting
    0x01,                                                   // bNumEndpoints
    0x03,                                                   // bInterfaceClass
    0x00,                                                   // bInterfaceSubClass
    0xff,                                                   // bInterfaceProtocol: Other
    0x00,                                                   // iInterface

    /* HID Descriptor (HIDAPI) */
    0x09,                                                   // bLength
    0x21,                                                   // bDescriptorType
    0x10, 0x01,                                             // bcdHID
    0x00,                                                   // bCountryCode
    0x01,                                                   // bNumDescriptors
    0x22,                                                   // bDescriptorType
    sizeof(HIDAPIRepDesc), 0x00,                            // wDescriptorLength

    /* Endpoint Descriptor (HIDAPI) */
    0x07,                                                   // bLength
    0x05,                                                   // bDescriptorType
    0x85,                                                   // bEndpointAddress: IN Endpoint 1
    0x03,                                                   // bmAttributes
    0x08, 0x00,                                             // wMaxPacketSize
    0xff,                                                   // bInterval: 255mS

    // Interface 3: CMSIS-DAP v2
    0x09, 0x04,
    0x03,        // bInterfaceNumber
    0x00,        // bAlternateSetting
    0x02,        // bNumEndpoints
    0xFF,        // bInterfaceClass: vendor
    0x00,        // bInterfaceSubClass
    0x00,        // bInterfaceProtocol
    0x04,        // iInterface: "CMSIS-DAP"

    // DAP EP Descriptor: bulk out.
    0x07, // bLength
    0x05, // bDescriptorType
    EP_DAP_RECV, // bEndpointAddress
    0x02, // bmAttributes (BULK)
    0x40,
    0x00, // wMaxPacketSize
    1,    // bInterval

    // DAP EP Descriptor: bulk in.
    0x07, // bLength
    0x05, // bDescriptorType
    0x80 | EP_DAP_SEND, // bEndpointAddress
    0x02, // bmAttributes (BULK)
    0x40,
    0x00, // wMaxPacketSize
    1,    // bInterval
};

struct usb_string_descriptor_struct {
	uint8_t bLength;
	uint8_t bDescriptorType;
	uint16_t wString[];
};
const static struct usb_string_descriptor_struct string0 __attribute__((section(".rodata"))) = {
	4,
	3,
	{0x0409}
};
const static struct usb_string_descriptor_struct string1 __attribute__((section(".rodata")))  = {
	sizeof(FUSB_STR_MANUFACTURER),
	3,
	FUSB_STR_MANUFACTURER
};
const static struct usb_string_descriptor_struct string2 __attribute__((section(".rodata")))  = {
	sizeof(FUSB_STR_PRODUCT),
	3,
	FUSB_STR_PRODUCT
};
const static struct usb_string_descriptor_struct string3 __attribute__((section(".rodata")))  = {
	sizeof(FUSB_STR_SERIAL),
	3,
	FUSB_STR_SERIAL
};
const static struct usb_string_descriptor_struct string4 __attribute__( ( section( ".rodata" ) ) ) = {
	sizeof( STR_INTERFACE ),
	3,
	STR_INTERFACE,
};

#define MS_VENDOR_CODE 0x5D // any value you don't already use as a bRequest

// clang-format off
static const uint8_t bos_descriptor[] = {
	// BOS header
	0x05, 0x0F,
	0x21, 0x00,             // wTotalLength (33)
	0x01,                   // bNumDeviceCaps

	// MS OS 2.0 platform capability
	0x1C, 0x10, 0x05, 0x00,
	0xDF, 0x60, 0xDD, 0xD8, 0x89, 0x45, 0xC7, 0x4C, // D8DD60DF-4589-4CC7-
	0x9C, 0xD2, 0x65, 0x9D, 0x9E, 0x64, 0x8A, 0x9F, // 9CD2-659D9E648A9F
	0x00, 0x00, 0x03, 0x06, // Windows 8.1+
	0xB2, 0x00,             // descriptor set length (178)
	MS_VENDOR_CODE,
	0x00,                   // bAltEnumCode
};

static const struct __attribute__((packed)) {
	uint8_t  headers[54];
	uint16_t name[21];
	uint16_t data_len;
	uint16_t data[40];
} msos20_descriptor = {
	{
		// Set header
		0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x06, 0xB2, 0x00,
		// Configuration subset (index 0)
		0x08, 0x00, 0x01, 0x00, 0x00, 0x00, 0xA8, 0x00,
		// Function subset (first interface = 3)
		0x08, 0x00, 0x02, 0x00, 0x03, 0x00, 0xA0, 0x00,
		// Compatible ID
		0x14, 0x00, 0x03, 0x00,
		'W', 'I', 'N', 'U', 'S', 'B', 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0,
		// Registry property: length 132, REG_MULTI_SZ, name length 42
		0x84, 0x00, 0x04, 0x00, 0x07, 0x00, 0x2A, 0x00,
	},
	u"DeviceInterfaceGUIDs",
	80,
	u"{CDB3B5AD-293B-4663-AA36-1AAE46463776}\0",
};
// clang-format on

// This table defines which descriptor data is sent for each specific
// request from the host (in wValue and wIndex).
const static struct descriptor_list_struct
{
	uint32_t lIndexValue;
	const uint8_t *addr;
	uint8_t length;
} descriptor_list[] = {
	{ 0x00000100, device_descriptor, sizeof( device_descriptor ) },
	{ 0x00000200, config_descriptor, sizeof( config_descriptor ) },
	// interface number // 2200 for hid descriptors.
	{ 0x00022200, HIDAPIRepDesc, sizeof( HIDAPIRepDesc ) },

	{ 0x00022100, config_descriptor + 84, 9 }, // Not sure why, this seems to be useful for Windows + Android.

	{ 0x00000f00, bos_descriptor, sizeof( bos_descriptor ) },
	{ 0x00000300, (const uint8_t *)&string0, 4 },
	{ 0x04090301, (const uint8_t *)&string1, string1.bLength },
	{ 0x04090302, (const uint8_t *)&string2, string2.bLength },
	{ 0x04090303, (const uint8_t *)&string3, string3.bLength },
	{ 0x04090304, (const uint8_t *)&string4, sizeof( STR_INTERFACE ) },
};
#define DESCRIPTOR_LIST_ENTRIES ((sizeof(descriptor_list))/(sizeof(struct descriptor_list_struct)) )


#endif

