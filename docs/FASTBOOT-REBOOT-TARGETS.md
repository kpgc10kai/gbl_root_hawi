# Fastboot reboot target commands

Branch: `feat/fastboot-reboot-targets`
Base: `fa9ddfb` on `main`

## Purpose

Port the target-specific reboot commands that `gbl-chainload`'s
`edk2-gbl-chainload` FastbootLib provides, without changing the BDS menu path.

```text
reboot-bootloader -> RebootDevice(FASTBOOT_MODE)
reboot-recovery   -> BCB boot-recovery + RebootDevice(RECOVERY_MODE)
reboot-fastboot   -> BCB boot-fastboot + RebootDevice(NORMAL_MODE)
```

The generic `reboot` command is unchanged and still performs a normal reset.

## Files changed

```text
submodules/uefi/edk2/QcomModulePkg/Library/FastbootLib/FastbootCmds.c
docs/FASTBOOT-REBOOT-TARGETS.md
```

No changes to:

```text
targets/*/resources/efisp/BOOTENTRIES
targets/*/resources/efisp/tools/ENTRIES
submodules/uefi/edk2/AndroidToolsPkg/Application/RebootTools/
```

The menu route remains available:

```text
Android Tools > Reboot Tools
  Reboot to Fastbootd
  Reboot to Bootloader
  Reboot to Recovery
  Reboot to System
  Back
```

## Host syntax

Modern fastboot clients translate:

```text
fastboot reboot recovery   -> reboot-recovery
fastboot reboot fastboot   -> reboot-fastboot
fastboot reboot bootloader -> reboot-bootloader
```

The server registers all three after the generic `reboot` entry.
`FastbootRegister` prepends, so the target-specific prefixes win.

If a client sends the literal space form as the generic `reboot` command,
the server still performs a normal reset. That host behavior is separate from
this server-side implementation.

## BCB writer

`WriteBcbCommand()` finds the misc partition by `gEfiMiscPartitionGuid`,
reads two blocks through `EFI_BLOCK_IO_PROTOCOL`, writes the command into the
`bootloader_message.Command` field, flushes, and returns.

```text
boot-recovery  -> recovery
boot-fastboot  -> Android fastbootd
```

This is the UFS path used by PYB110. NAND misc-page selection is not
implemented in this branch.

## Restore the original behavior

The original implementation is untouched on `main`.

```sh
git switch main
# or, to revert only this commit while staying on the feature branch:
git revert <this-branch-commit>
```

The original build artifacts remain in `gbl-build-artifacts/`.
Feature artifacts are in `gbl-build-artifacts-reboot/`.

## Verification

```text
BDS.efi contains:
  reboot-recovery
  reboot-fastboot
  reboot-bootloader
  Failed to write BCB boot-recovery
  Failed to write BCB boot-fastboot

No changes to Reboot Tools or BOOTENTRIES.
No device test was performed.
```
