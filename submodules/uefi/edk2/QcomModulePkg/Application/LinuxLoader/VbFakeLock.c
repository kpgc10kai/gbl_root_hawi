/** @file
  Mode-1 VerifiedBoot overlay for hawi.

  This mirrors gbl-chainload's FakelockOverlay policy at the protocol boundary:
  reads are returned as locked, writes are swallowed. It is intentionally
  installed before the default boot.efi and before FastbootInitialize so both
  the stock loader's fastboot path and the Android loader see the overlay.
**/
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/EFIVerifiedBoot.h>

#include "VbFakeLock.h"

STATIC QCOM_VB_RW_DEVICE_STATE  mOriginalRwDeviceState = NULL;
STATIC EFI_GUID                 mVbProtocolGuid = EFI_VERIFIEDBOOT_PROTOCOL_GUID;

/* DeviceInfo layout: magic[13], then is_unlocked, is_unlock_critical. */
#define VB_DEVICE_INFO_UNLOCK_OFFSET           13
#define VB_DEVICE_INFO_UNLOCK_CRITICAL_OFFSET  14

STATIC
EFI_STATUS
EFIAPI
HookedVbRwDeviceState (
  IN     QCOM_VERIFIEDBOOT_PROTOCOL *This,
  IN     vb_device_state_op_t        Op,
  IN OUT UINT8                      *Buf,
  IN     UINT32                      BufLen
  )
{
  EFI_STATUS Status;

  if (Op == WRITE_CONFIG) {
    DEBUG ((EFI_D_INFO, "vb-fakelock: WRITE_CONFIG swallowed (len=%u)\n", BufLen));
    return EFI_SUCCESS;
  }

  if (mOriginalRwDeviceState == NULL)
    return EFI_NOT_READY;

  Status = mOriginalRwDeviceState (This, Op, Buf, BufLen);
  if (EFI_ERROR (Status) || Op != READ_CONFIG || Buf == NULL)
    return Status;

  if (BufLen > VB_DEVICE_INFO_UNLOCK_CRITICAL_OFFSET) {
    Buf[VB_DEVICE_INFO_UNLOCK_OFFSET]          = 0;
    Buf[VB_DEVICE_INFO_UNLOCK_CRITICAL_OFFSET] = 0;
    DEBUG ((EFI_D_INFO, "vb-fakelock: READ_CONFIG -> locked (len=%u)\n", BufLen));
  }

  return Status;
}

EFI_STATUS
InstallVbFakeLock (VOID)
{
  QCOM_VERIFIEDBOOT_PROTOCOL *VbIntf = NULL;
  EFI_STATUS                  Status;

  Status = gBS->LocateProtocol (&mVbProtocolGuid, NULL, (VOID **)&VbIntf);
  if (EFI_ERROR (Status) || VbIntf == NULL) {
    DEBUG ((EFI_D_ERROR, "vb-fakelock: VB protocol not found: %r\n", Status));
    return Status;
  }

  if (VbIntf->VBRwDeviceState == HookedVbRwDeviceState)
    return EFI_SUCCESS;

  mOriginalRwDeviceState = VbIntf->VBRwDeviceState;
  VbIntf->VBRwDeviceState = HookedVbRwDeviceState;
  DEBUG ((EFI_D_INFO, "vb-fakelock: installed\n"));
  return EFI_SUCCESS;
}
