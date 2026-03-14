/*
 Copyright (C) 2009,2010  Brendan Barclay

 This License is non-exclusive, non-transferrable and issued under
 the agreement of these terms and conditions.

 This License applies to any program or other work distributed with this 
 notice.  The "Program", below, refers to any such program or work, 
 and a "work based on the Program" means either the Program or any derivative
 work under copyright law: that is to say, a work containing the Program or a
 portion of it, either verbatim or with modifications and/or translated into
 another language.  Each licensee is addressed as "you".

 You may not copy, modify, sublicense, or distribute the Program
 without prior written permission from copyright holder.  Any attempt
 otherwise to copy, modify, sublicense or distribute the Program is
 void, and will automatically terminate your rights under this License.

 THERE IS NO WARRANTY FOR THE PROGRAM, TO THE EXTENT PERMITTED BY APPLICABLE
 LAW. EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT HOLDERS AND/OR
 OTHER PARTIES PROVIDE THE PROGRAM "AS IS" WITHOUT WARRANTY OF ANY KIND, EITHER
 EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.  THE ENTIRE RISK AS TO
 THE QUALITY AND PERFORMANCE OF THE PROGRAM IS WITH YOU.  SHOULD THE PROGRAM
 PROVE DEFECTIVE, YOU ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR
 CORRECTION.
*/
#ifndef _ETPUBHWID_H
#define _ETPUBHWID_H

/* COMMON */
int etpub_sys_id_is_unique(char nuid[])
{
  int cnt = 0;
  int x;
  int len = strlen(nuid);
  int max = len/2;

  for(x = 0; x < len; x++) {
    if(nuid[x] == '0') {
      cnt++;
    }
  }

  if(cnt >= max) {
    return 0;
  }

  return 1;
}



#ifdef __MACOS__
int etpub_sys_get_macaddr(char *macaddr) {
	return -1;
}
#endif


/* LINUX */
#ifdef __linux__
#include <unistd.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <linux/if.h>

int etpub_sys_get_macaddr(char *macaddr)
{
    struct ifreq ifr;
    struct ifreq *IFR;
    struct ifconf ifc;
    char buf[1024];
    unsigned char addr[6];
    char hwstring[31] = "";
    char tmp[11] = "";
    int x = 0;
    int s, i;

    s = socket(AF_INET, SOCK_DGRAM, 0);
    if(s == -1) {
      return -1;
    }

    ifc.ifc_len = sizeof(buf);
    ifc.ifc_buf = buf;
    ioctl(s, SIOCGIFCONF, &ifc);

    IFR = ifc.ifc_req;
    for (i = ifc.ifc_len / sizeof(struct ifreq); --i >= 0; IFR++) {
        strcpy(ifr.ifr_name, IFR->ifr_name);
        if (ioctl(s, SIOCGIFFLAGS, &ifr) == 0) {
            if (! (ifr.ifr_flags & IFF_LOOPBACK)) {
                if (ioctl(s, SIOCGIFHWADDR, &ifr) == 0) {
                    if(x > 1) { break; }
                    bcopy( ifr.ifr_hwaddr.sa_data, addr, 6);
                    sprintf(tmp, "%2.2x%2.2x%2.2x%2.2x%2.2x", addr[1], addr[2], addr[3], addr[4], addr[5]);
                    strcat(hwstring, tmp);
                    x++;
                }
            }
        }
    }

    close(s);

    strcpy(macaddr, hwstring);
    return 0;
}
#endif


/* WINDOWS */
#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <Windows.h>
#include <Iphlpapi.h>
#include <winioctl.h>
#pragma comment(lib, "iphlpapi.lib")
// HD structure
#define ID_CMD 0xEC            // Returns ID sector for ATA
#define SMART_GET_VERSION      CTL_CODE(IOCTL_DISK_BASE, 0x0020, METHOD_BUFFERED, FILE_READ_ACCESS)

typedef struct _IDENTIFY_DATA {
    USHORT GeneralConfiguration;            // 00 00
    USHORT NumberOfCylinders;               // 02  1
    USHORT Reserved1;                       // 04  2
    USHORT NumberOfHeads;                   // 06  3
    USHORT UnformattedBytesPerTrack;        // 08  4
    USHORT UnformattedBytesPerSector;       // 0A  5
    USHORT SectorsPerTrack;                 // 0C  6
    USHORT VendorUnique1[3];                // 0E  7-9
    USHORT SerialNumber[10];                // 14  10-19
    USHORT BufferType;                      // 28  20
    USHORT BufferSectorSize;                // 2A  21
    USHORT NumberOfEccBytes;                // 2C  22
    USHORT FirmwareRevision[4];             // 2E  23-26
    USHORT ModelNumber[20];                 // 36  27-46
    UCHAR  MaximumBlockTransfer;            // 5E  47
    UCHAR  VendorUnique2;                   // 5F
    USHORT DoubleWordIo;                    // 60  48
    USHORT Capabilities;                    // 62  49
    USHORT Reserved2;                       // 64  50
    UCHAR  VendorUnique3;                   // 66  51
    UCHAR  PioCycleTimingMode;              // 67
    UCHAR  VendorUnique4;                   // 68  52
    UCHAR  DmaCycleTimingMode;              // 69
    USHORT TranslationFieldsValid:1;        // 6A  53
    USHORT Reserved3:15;
    USHORT NumberOfCurrentCylinders;        // 6C  54
    USHORT NumberOfCurrentHeads;            // 6E  55
    USHORT CurrentSectorsPerTrack;          // 70  56
    ULONG  CurrentSectorCapacity;           // 72  57-58
    USHORT CurrentMultiSectorSetting;       //     59
    ULONG  UserAddressableSectors;          //     60-61
    USHORT SingleWordDMASupport : 8;        //     62
    USHORT SingleWordDMAActive : 8;
    USHORT MultiWordDMASupport : 8;         //     63
    USHORT MultiWordDMAActive : 8;
    USHORT AdvancedPIOModes : 8;            //     64
    USHORT Reserved4 : 8;
    USHORT MinimumMWXferCycleTime;          //     65
    USHORT RecommendedMWXferCycleTime;      //     66
    USHORT MinimumPIOCycleTime;             //     67
    USHORT MinimumPIOCycleTimeIORDY;        //     68
    USHORT Reserved5[2];                    //     69-70
    USHORT ReleaseTimeOverlapped;           //     71
    USHORT ReleaseTimeServiceCommand;       //     72
    USHORT MajorRevision;                   //     73
    USHORT MinorRevision;                   //     74
    USHORT Reserved6[50];                   //     75-126
    USHORT SpecialFunctionsEnabled;         //     127
    USHORT Reserved7[128];                  //     128-255
} IDENTIFY_DATA, *PIDENTIFY_DATA;


char *etpub_sys_convert_to_string(DWORD data[256], int firstIndex, int lastIndex)
{
   static char string[1024];
   int index = 0;
   int position = 0;

   // each integer has two characters stored in it backwards
   for(index = firstIndex; index <= lastIndex; index++)
   {
      // get high byte for 1st character
      string[position] = (char) (data[index] / 256);
      if(string[position] != ' ') {
        position++;
      }

      // get low byte for 2nd character
      string[position] = (char) (data[index] % 256);
      if(string[position] != ' ') {
        position++;
      }
   }

   string[position] = '\0';

   // cut off the trailing blanks
   for(index = position - 1; index > 0 && ' ' == string[index]; index--) {
     string[index] = '\0';
   }

   return string;
}

int etpub_sys_get_hd_id(char *hwid)
{
   int done = FALSE;
   int drive = 0;
   DWORD BytesReturned = 0;
   DWORD diskdata[256];
   int y = 0;
   char driveName [256];

   for (drive = 0; drive < 1; drive++)
   {
      HANDLE hPhysicalDriveIOCTL = 0;

      sprintf (driveName, "\\\\.\\PhysicalDrive%d", drive);

      hPhysicalDriveIOCTL = CreateFile (driveName,
                               GENERIC_READ | GENERIC_WRITE, 
                               FILE_SHARE_DELETE | FILE_SHARE_READ | FILE_SHARE_WRITE, 
							   NULL, OPEN_EXISTING, 0, NULL);

      if (hPhysicalDriveIOCTL != INVALID_HANDLE_VALUE)
      {
         GETVERSIONINPARAMS GetVersionParams;
         DWORD cbBytesReturned = 0;

         memset ((void*) & GetVersionParams, 0, sizeof(GetVersionParams));

         if ( DeviceIoControl (hPhysicalDriveIOCTL, SMART_GET_VERSION, NULL, 0,
     			   &GetVersionParams, sizeof (GETVERSIONINPARAMS),
			   &cbBytesReturned, NULL) )
         {
		ULONG CommandSize = sizeof(SENDCMDINPARAMS) + IDENTIFY_BUFFER_SIZE;
        PSENDCMDINPARAMS Command = (PSENDCMDINPARAMS) malloc (CommandSize);

		Command -> irDriveRegs.bCommandReg = ID_CMD;
	        if ( DeviceIoControl (hPhysicalDriveIOCTL, 
				          SMART_RCV_DRIVE_DATA, Command, sizeof(SENDCMDINPARAMS),
					  Command, CommandSize, &BytesReturned, NULL) )
            	{
                  USHORT *pIdSector = (USHORT *) (PIDENTIFY_DATA) ((PSENDCMDOUTPARAMS) Command) -> bBuffer;

                  for (y = 0; y < 256; y++) {
                    diskdata [y] = pIdSector [y];
			      }

                  strcpy(hwid, etpub_sys_convert_to_string(diskdata, 10, 19));
                  done = TRUE;
		        }

                CloseHandle (hPhysicalDriveIOCTL);
		        free (Command);
	        }
       }
   }

   return done;
}

int etpub_sys_get_vol_id(char *uniqid) {
  int x = 0;
  char data[64];
  char buf_volname[MAX_PATH] = "";
  DWORD buf_volser;
  char buf_fsname[MAX_PATH] = "";

  x = GetVolumeInformation(NULL, (LPSTR)buf_volname, sizeof(buf_volname), &buf_volser, NULL, NULL, (LPSTR)buf_fsname, sizeof(buf_fsname));
  if(x == 0) {
    return -1;
  }

  sprintf(data, "%u", buf_volser);

  strcpy(uniqid, data);
  return 0;
}

int etpub_sys_get_macaddr(char *macaddr)
{
    IP_ADAPTER_INFO AdapterInfo[12];
    PIP_ADAPTER_INFO pAdapterInfo;
    char hwstring[31] = "";
    char tmp[11] = "";
    int x = 0;
    DWORD dwBufLen = sizeof(AdapterInfo);

    DWORD dwStatus = GetAdaptersInfo(AdapterInfo, &dwBufLen);

    pAdapterInfo = AdapterInfo;
    do {
        if(pAdapterInfo->Type == MIB_IF_TYPE_ETHERNET) {
          sprintf(tmp, "%02X%02X%02X%02X%02X", pAdapterInfo->Address[1], pAdapterInfo->Address[2], 
            pAdapterInfo->Address[3], pAdapterInfo->Address[4], pAdapterInfo->Address[5]);
	  strcat(hwstring, tmp);
	  x++;
	}
	pAdapterInfo = pAdapterInfo->Next;
    }
    while(pAdapterInfo && (x < 2));

    strcpy(macaddr, hwstring);
    return 0;
}
#endif


#endif
