/* A pretend laptop battery for QEMU, which has none: 64 % and discharging when first read, then plugged in and charging, 7 % more at
   every reading. BAT1 is an empty slot. EC0 is an embedded controller at ports where QEMU has no device, so it never answers: BAT2
   asks it for its state, and that failure must neither hang the system nor hide BAT0. LCDP is a screen at 60 % brightness; its
   "brighter" key is pressed once, at the second reading.
   Compile:  iasl -p tools/dev/battery tools/dev/battery.asl     (iasl: the acpica package; battery.aml is checked in)
   Use:      QEMU_EXTRA="-acpitable file=tools/dev/battery.aml" tools/dev/drive.py ... */
DefinitionBlock ("", "SSDT", 2, "WILLOW", "BATTERY", 1)
{
    Scope (\_SB)
    {
        Name (LEFT, 3200)
        Name (CNT, 0)
        Device (AC0)
        {
            Name (_HID, "ACPI0003")
            Method (_PSR) { Return (LGreater (CNT, 1)) }
        }
        Device (BAT0)
        {
            Name (_HID, EisaId ("PNP0C0A"))
            Name (_UID, 0)
            Method (_STA) { Return (0x1F) }
            Method (_BIF) { Return (Package () { 1, 6000, 5000, 1, 7600, 500, 200, 10, 10, "Pretend", "0", "LION", "Willows" }) }
            Method (_BST)
            {
                Increment (CNT)
                If (LEqual (CNT, 2)) { Notify (\_SB.GFXP.LCDP, 0x86) }
                If (LGreater (CNT, 1)) { Add (LEFT, 350, LEFT) Return (Package () { 2, 900, LEFT, 7700 }) }
                Return (Package () { 1, 900, LEFT, 7700 })
            }
        }
        Device (GFXP)
        {
            Name (_HID, "WILL0001")
            Device (LCDP)
            {
                Name (_ADR, 0x0400)
                Name (LEV, 60)
                Method (_BCL) { Return (Package () { 100, 60, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 }) }
                Method (_BCM, 1) { Store (Arg0, LEV) }
                Method (_BQC) { Return (LEV) }
            }
        }
        Device (BAT1)
        {
            Name (_HID, EisaId ("PNP0C0A"))
            Name (_UID, 1)
            Method (_STA) { Return (0x0F) }
        }
        Device (EC0)
        {
            Name (_HID, EisaId ("PNP0C09"))
            Name (_CRS, ResourceTemplate () { IO (Decode16, 0x0A62, 0x0A62, 0, 1) IO (Decode16, 0x0A66, 0x0A66, 0, 1) })
            OperationRegion (ERAM, EmbeddedControl, 0, 0xFF)
            Field (ERAM, ByteAcc, NoLock, Preserve) { Offset (0x10), STAT, 8, REMA, 16 }
        }
        Device (BAT2)
        {
            Name (_HID, EisaId ("PNP0C0A"))
            Name (_UID, 2)
            Method (_STA) { Return (0x1F) }
            Name (PBST, Package () { 0, 0, 0, 7700 })
            Method (_BST)
            {
                Store (\_SB.EC0.STAT, Index (PBST, 0))
                Store (\_SB.EC0.REMA, Index (PBST, 2))
                Return (PBST)
            }
        }
    }
}
