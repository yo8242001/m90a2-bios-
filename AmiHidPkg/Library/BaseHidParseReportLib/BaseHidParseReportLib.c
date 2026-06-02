//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file ParseReport.c
    HID parser library.

**/

#include <Base.h>
#include <Uefi.h>
#include <Library/BaseHidParseReportLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>

//
// HID device support list
//
STATIC  HID_DEVICE_USAGE_TABLE    gValidUsage[] = {
    //
    // Generic Desktop Page 0x0001
    //
    {SET_USAGE(HID_UP_GENDESK, HID_GENDESK_POINTER)             , HID_DEV_TYPE_POINT},           // Pointer
    {SET_USAGE(HID_UP_GENDESK, HID_GENDESK_MOUSE)               , HID_DEV_TYPE_MOUSE},           // Mouse
    {SET_USAGE(HID_UP_GENDESK, HID_GENDESK_KEYBOARD)            , HID_DEV_TYPE_KEYBOARD},        // Keyboard

    //
    // Digitizer Page 0x000D
    //
    {SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_PEN)             , HID_DEV_TYPE_POINT},           // Pen
    {SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_TOUCH_SCREEN)    , HID_DEV_TYPE_POINT},           // Touch Screen
    {SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_TOUCH_PAD)       , HID_DEV_TYPE_POINT},           // Touch Pad
    {SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_MULTIPLE_POINT)  , HID_DEV_TYPE_POINT},           // Mulitiple Point Digitizer
    {SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_FINGER)          , HID_DEV_TYPE_POINT},           // Finger
};

/**

    Get report field value is based on the report field description.

    @param[in]  ReportData       Data payload
    @param[in]  BitOffset        The data offset in bit
    @param[in]  BitLength        The data length

    @retval UINTN The value of HID report field.

**/
UINTN
EFIAPI
HidGetReportFieldData (
    IN      UINT8       *ReportData,
    IN      UINTN       BitOffset,
    IN      UINTN       BitLength
    )
{
    UINTN       ByteShift;
    UINTN       BitShift;
    UINTN       *Start;
    UINTN       MaskBit;
    UINTN       RetVal;

    MaskBit   = (1 << BitLength) - 1;
    ByteShift = BitOffset / 8;
    BitShift  = BitOffset % 8;

    Start = (UINTN *) (ReportData + ByteShift);
    RetVal = (*Start >> BitShift) & MaskBit;
    return RetVal;
}

/**

    Set report field value is based on the report field description.

    @param[in]  ReportData       Data payload
    @param[in]  BitOffset        The data offset in bit
    @param[in]  BitLength        The data length
    @param[in]  NewValue         To assign value to corresponding report field

    @retval VOID

**/
VOID
EFIAPI
HidSetReportFieldData (
    IN      UINT8       *ReportData,
    IN      UINT32      BitOffset,
    IN      UINT32      BitLength,
    IN      UINTN       NewValue
    )
{
    UINTN       ByteShift;
    UINTN       BitShift;
    UINTN       *Start;
    UINTN       MaskBit;
    UINTN       Value;

    MaskBit   = (1 << BitLength) - 1;
    ByteShift = BitOffset / 8;
    BitShift  = BitOffset % 8;

    Start = (UINTN *) (ReportData + ByteShift);
    Value = (*Start >> BitShift) & (~MaskBit);
    Value |= NewValue;
    *Start = Value;
}

/**

    Get the data offset for this usage in the specified report field description.

    @param[in]  Field      To prepare query report field.
    @param[in]  Usage      To query usage data.

    @retval UINTN   Hid usage offset in one of HID report field.

**/
UINTN
EFIAPI
HidGetUsageOffset (
    IN      HID_REPORT_FIELD            *Field,
    IN      UINT32                      Usage
    )
{
    UINTN Index;

    for (Index = 0; Index < Field->MaxUsage; Index++) {
        if (Usage == Field->Usage[Index]) {
            return Field->ReportOffset + (Field->ReportSize * Index);
        }
    }

    return 0;
}

/**

    Get the entire hid report filed based on the specified usage.

    @param[in]  HidReport  The instance of HID_REPORT, that contains many report fileds.
    @param[in]  Usage      To query usage data.

    @retval HID_REPORT_FIELD*      A pointer to points HID_REPORT_FIELD instance.
    @retval NULL                   Can not find match report field.

**/
HID_REPORT_FIELD*
EFIAPI
HidGetReportFieldByUsage (
    IN      HID_REPORT          *HidReport,
    IN      UINT32              Usage
    )
{
    HID_REPORT_FIELD            *Field = NULL;
    UINTN                       FieldIdx = 0;
    UINTN                       UsageIdx = 0;

    for (FieldIdx = 0; FieldIdx < HidReport->FieldCount; FieldIdx++) {
        Field = HidReport->Fields[FieldIdx];

        //
        // If the first Usage Page is not equal, go the next one field
        //
        if (GET_USAGE_PAGE(Field->Usage[0]) != GET_USAGE_PAGE(Usage)) {
            continue;
        }

        for (UsageIdx = 0; UsageIdx < Field->MaxUsage; UsageIdx++) {
            if (Field->Usage[UsageIdx] == Usage) {
                return Field;
            }
        }
    }

    return NULL;
}

/**

    Get the entire hid report based on repor id.

    @param[in]  HidReport  The instance of HID_REPORT, that contains many report fileds.
    @param[in]  Usage      To query usage data.

    @retval HID_REPORT     A pointer to points HID_REPORT instance.
    @retval NULL           Can not find match report .

**/
HID_REPORT*
EFIAPI
HidGetReportById (
    IN      HID_REPORT_LIST         *HidReportList,
    IN      UINT8                   ReportId,
    IN      HID_REPORT_TYPE_ENUM    ReportType
    )
{
    LIST_ENTRY          *List;
    LIST_ENTRY          *Node   = NULL;
    HID_REPORT          *Report = NULL;

    List = &HidReportList->ReportList[ReportType];

    for (Node = GetFirstNode(List); !IsNull(List, Node); Node = GetNextNode (List, Node)) {
        Report = HID_REPORT_FROM_LIST_NODE (Node);
        if (Report->ReportId == ReportId) {
            return Report;
        }
    }

    return NULL;
}


/**

    Test the usage whether support in hid device list, if support return the
    corresponding device type, otherwise return HID_DEV_TYPE_UNSUPPORTED.

    @param[in]  Usage                   To search usage data.

    @retval HID_DEV_TYPE_UNSUPPORTED    Can not find match hid device type.
    @retval Others                      HID support device type.

**/
STATIC
HID_DEV_TYPE_ENUM
HidDeviceTypeMapping (
    IN      UINT32          Usage
    )
{
    UINTN     Index = 0;
    UINTN     DevTypeMapSize = 0;

    DevTypeMapSize = sizeof (gValidUsage) / sizeof (HID_DEVICE_USAGE_TABLE);
    for (Index = 0; Index < DevTypeMapSize; Index++) {
        if (Usage == gValidUsage[Index].Usage) {
            return gValidUsage[Index].HidDevType;
        }
    }

    return HID_DEV_TYPE_UNSUPPORTED;
}

/**
    Dump the hid report field information.

    @param[in] Field  A pointer to points HID_REPORT_FIELD instance.

    @retval VOID

**/
VOID
EFIAPI
HidReportFieldDump (
    IN      HID_REPORT_FIELD        *Field
    )
{
    UINT16 Index, UsageCount;
    UINT8  ReportFlag, ReportType;

    ReportFlag = Field->ReportFlag;
    ReportType = Field->ReportType;
    UsageCount = Field->MaxUsage > 0x10 ? 0x10 : Field->MaxUsage; // Maximum usage count to dump.

    DEBUG((DEBUG_INFO, "Field->FieldIdx         = %03d\n", Field->FieldIdx));
    DEBUG((DEBUG_INFO, "Field->MaxUsage         = 0x%x\n", Field->MaxUsage));
    for (Index = 0; Index < UsageCount; Index++) {
        DEBUG((DEBUG_INFO, "Field->Usage[%03d]    = 0x%x\n", Index, Field->Usage[Index]));
    }
    DEBUG((DEBUG_INFO, "Field->ReportFlag       = 0x%x (%a|%a|%a|%a|%a|%a|%a|%a)\n",
            ReportFlag,
            (ReportFlag & HID_MAIN_ITEM_CONSTANT)     ? "Constant"     : "Data",
            (ReportFlag & HID_MAIN_ITEM_VARIABLE)     ? "Variable"     : "Array",
            (ReportFlag & HID_MAIN_ITEM_RELATIVE)     ? "Relative"     : "Absolute",
            (ReportFlag & HID_MAIN_ITEM_WRAP)         ? "Wrap"         : "No Wrap",
            (ReportFlag & HID_MAIN_ITEM_NONLINEAR)    ? "Non Linear"   : "Linear",
            (ReportFlag & HID_MAIN_ITEM_NO_PREFERRED) ? "No Preferred" : "Preferred State",
            (ReportFlag & HID_MAIN_ITEM_NULL_STATE)   ? "Null State"   : "No Null Pos",
            (ReportFlag & HID_MAIN_ITEM_VOLATILE)     ? "Volatile"     : "Non Vol"
            ));
    DEBUG((DEBUG_INFO, "Field->ReportOffset     = 0x%x\n",  Field->ReportOffset));
    DEBUG((DEBUG_INFO, "Field->ReportType       = 0x%x (%a)\n",
            ReportType,
            ReportType == INPUT_REPORT   ? "INPUT"   :
            ReportType == OUTPUT_REPORT  ? "OUTPUT"  :
            ReportType == FEATURE_REPORT ? "FEATURE" : "None"
            ));
    DEBUG((DEBUG_INFO, "Field->ReportSize       = 0x%x\n", Field->ReportSize));
    DEBUG((DEBUG_INFO, "Field->ReportCount      = 0x%x\n", Field->ReportCount));
    DEBUG((DEBUG_INFO, "Field->LogicMin         = %d\n", Field->LogicMin));
    DEBUG((DEBUG_INFO, "Field->LogicMax         = %d\n", Field->LogicMax));
    DEBUG((DEBUG_INFO, "Field->PhysicalMin      = %d\n", Field->PhysicalMin));
    DEBUG((DEBUG_INFO, "Field->PhysicalMax      = %d\n", Field->PhysicalMax));
    DEBUG((DEBUG_INFO, "Field->UnitExponent     = 0x%x\n", Field->UnitExponent));
    DEBUG((DEBUG_INFO, "Field->Unit             = 0x%x\n", Field->Unit));
    DEBUG((DEBUG_INFO, "===================================================\n\n"));
}

/**
    Dump the hid report information.

    @param[in] HidReportList  A pointer to points HID_REPORT_LIST instance.

    @retval VOID

**/
VOID
EFIAPI
HidReportDump (
    IN      HID_REPORT          *HidReport
    )
{
    UINTN                   FieldCount;

    DEBUG ((DEBUG_INFO, "Report TLC Usage  = 0x%x (0x%08x)\n", HidReport->TopLvlColUsage, HidDeviceTypeMapping(HidReport->TopLvlColUsage)));
    DEBUG ((DEBUG_INFO, "Hid Dev Type      = 0x%x\n", HidReport->HidDevType));
    DEBUG ((DEBUG_INFO, "Report id         = 0x%x (%d)\n", HidReport->ReportId, HidReport->ReportId));
    DEBUG ((DEBUG_INFO, "Report type       = 0x%x\n", HidReport->ReportType));
    DEBUG ((DEBUG_INFO, "Report size       = 0x%x\n", HidReport->ReportTotalSize));
    DEBUG ((DEBUG_INFO, "Report FieldCount = 0x%x\n\n", HidReport->FieldCount));

    for (FieldCount = 0; FieldCount < HidReport->FieldCount; FieldCount++) {
        HidReportFieldDump(HidReport->Fields[FieldCount]);
    }
}


/**
    Dump the list of hid report information.

    @param[in] HidReportList  A pointer to points HID_REPORT_LIST instance.

    @retval VOID

**/
VOID
EFIAPI
HidReportListDump (
    IN      HID_REPORT_LIST         *HidReportList,
    IN      HID_REPORT_TYPE_ENUM    ReportType
    )
{
    LIST_ENTRY              *List;
    LIST_ENTRY              *Link = NULL;
    HID_REPORT              *HidReport = NULL;

    List = &HidReportList->ReportList[ReportType];
    if (List == NULL) {
        return;
    }

    for (Link = GetFirstNode(List); !IsNull(List, Link); Link = GetNextNode (List, Link)) {
        HidReport = HID_REPORT_FROM_LIST_NODE(Link);
        if (HidReport) {
            HidReportDump (HidReport);
        }
    }
}


/**
    Free the resource allocated by HID_REPORT_LIST instance.

    @param[in] HidReportList  A pointer to points HID_REPORT_LIST instance.

    @retval VOID

**/
VOID
EFIAPI
HidReportFreeResource (
    IN       HID_REPORT_LIST       *HidReportList
    )
{
    HID_REPORT_TYPE_ENUM            RptType;
    UINTN                           RptField;
    LIST_ENTRY                      *ReportList = NULL;
    LIST_ENTRY                      *Node;
    LIST_ENTRY                      *NextNode;
    HID_REPORT                      *HidReport = NULL;

    for (RptType = INPUT_REPORT; RptType < HID_REPORT_TYPES_MAX; RptType++) {
        ReportList = &HidReportList->ReportList[RptType];
        if (ReportList) {
            HID_REPORT_LIST_FOR_EACH_SAFE (Node, NextNode, ReportList) {
                HidReport = HID_REPORT_FROM_LIST_NODE (Node);
                if (HidReport) {
                    for (RptField = 0; RptField < HidReport->FieldCount; RptField++) {
                        FreePool (HidReport->Fields[RptField]);
                    }
                    RemoveEntryList(&HidReport->List);
                    FreePool (HidReport);
                }
            }
        }
    }
}

/**
    Get next HID item from report descriptor.

    @param  StartPos          Start position of the HID item to get.
    @param  EndPos            End position of the range to get the the next HID item.
    @param  HidItem           Buffer for the HID Item to return.

    @return Pointer to end of the HID item returned.
            NULL if no HID item retrieved.

**/
STATIC
UINT8*
GetNextHidItem (
    IN      UINT8       *Start,
    IN      UINT8       *End,
    OUT     HID_ITEM    *HidItem
    )
{
    UINT8                Data;

    if ((End - Start) <= 0) {
        return NULL;
    }

    Data = *Start++;

    //
    // Bit format of prefix byte:
    // Bits 0-1: Size
    // Bits 2-3: Type
    // Bits 4-7: Tag
    //
    HidItem->Type = BitFieldRead8 (Data, 2, 3);
    HidItem->Tag  = BitFieldRead8 (Data, 4, 7);

    if (HidItem->Tag == HID_ITEM_TAG_LONG) {
        //
        // Long Items are not supported, although we try to parse it.
        //
        HidItem->Format = HID_ITEM_FORMAT_LONG;

        if ((End - Start) >= 2) {
            HidItem->Size = *Start++;
            HidItem->Tag  = *Start++;

            if ((End - Start) >= HidItem->Size) {
                HidItem->Data.LongData = Start;
                Start = Start + HidItem->Size;
                return Start;
            }
        }
    } else {
        //
        // For short item parser
        //
        HidItem->Format = HID_ITEM_FORMAT_SHORT;
        HidItem->Size   = BitFieldRead8 (Data, 0, 1);

        switch (HidItem->Size) {
            case 0:
                //
                // No Data
                //
                return Start;

            case 1:
                //
                //  One byte
                //
                if ((End - Start) >= 1) {
                    HidItem->Data.Uint8 = *Start;
                    Start += 1;
                    return Start;
                }
                break;

            case 2:
                //
                // Two bytes
                //
                if ((End - Start) >= 2) {
                    HidItem->Data.Uint16 = *(UINT16*)Start;
                    Start += 2;
                    return Start;
                }
                break;

            case 3:
                //
                // four bytes, ajdust the item size
                //
                HidItem->Size = 4;
                if ((End - Start) >= 4) {
                    HidItem->Data.Uint32 = *(UINT32*)Start;
                    Start += 4;
                    return Start;
                }
                break;
        }
    }

    return NULL;
}

/**

    Obtain the data of item with unsigned.

    @param[in] HidItem         A pointer to points HID_ITEM instance.

    @retval UINT32          HidItem unsigned data

**/
STATIC
UINT32
GetHidItemUnsignedData (
    IN  HID_ITEM    *HidItem
    )
{
    switch (HidItem->Size) {
        case 1: return HidItem->Data.Uint8;
        case 2: return HidItem->Data.Uint16;
        case 4: return HidItem->Data.Uint32;
    }

    return 0;
}

/**

    Obtain the data of item with signed.

    @param[in] HidItem         A pointer to points HID_ITEM instance.

    @retval INT32           HidItem signed data

**/
STATIC
INT32
GetHidItemSignedData (
    IN  HID_ITEM    *HidItem
    )
{
    switch (HidItem->Size) {
        case 1: return HidItem->Data.Int8;
        case 2: return HidItem->Data.Int16;
        case 4: return HidItem->Data.Int32;
    }

    return 0;
}

/**
    Add a new field to save the HID report field description.

    @param[in] Parser               A pointer to points HID_PARSER instance.
    @param[in] ReportType           Input, output, feature report type.
    @param[in] ReportFlag           HID main item flag (volatile, array, ...)

    @retval EFI_SUCCESS             HID add field success.
    @retval EFI_OUT_OF_RESOURCES    The request could not be completed due to a lack of resources.

**/
STATIC
EFI_STATUS
HidAddField (
    IN      HID_PARSER              *Parser,
    IN      HID_REPORT_TYPE_ENUM    ReportType,
    IN      UINT8                   ReportFlag
    )
{
    UINT32                      MaxUsagesCount = 0;
    UINT32                      UsageId;
    UINT16                      Index = 0;
    UINT32                      Offset;
    HID_REPORT                  *HidReport;
    HID_REPORT_FIELD            *NewField;

    Offset = 0;

    HidReport = HidGetReportById (
            Parser->HidReportList,
            Parser->Global.ReportId,
            ReportType
            );

    if (HidReport == NULL) {
        HidReport = AllocateZeroPool (sizeof (HID_REPORT));
        if (HidReport == NULL) {
            return EFI_OUT_OF_RESOURCES;
        }

        HidReport->Signature                  = HID_REPORT_SIGNATURE;
        HidReport->TopLvlColUsage             = Parser->CollectionStack[0].Usage;
        HidReport->HidDevType                 = HidDeviceTypeMapping(HidReport->TopLvlColUsage);
        HidReport->ReportId                   = Parser->Global.ReportId;
        HidReport->ReportType                 = ReportType;
        HidReport->ReportTotalSize            = 0;
        InsertTailList (&Parser->HidReportList->ReportList[ReportType], &HidReport->List);

        if (HidReport->ReportId != 0) {
            Parser->HidReportList->ReportNumbered[ReportType] = TRUE;
        }
    }

    Offset = HidReport->ReportTotalSize;
    HidReport->ReportTotalSize += Parser->Global.ReportSize * Parser->Global.ReportCount;

    if (Parser->Local.UsageMax != 0) {
        MaxUsagesCount = Parser->Local.UsageMax - Parser->Local.UsageMin + 1;
    } else if (Parser->Local.UsageIndex != 0) {
        MaxUsagesCount = Parser->Local.UsageIndex;
    }

    //
    // Ignore padding fields
    //
    if (MaxUsagesCount == 0) {
        return EFI_SUCCESS;
    }

    NewField = AllocateZeroPool (
            sizeof (HID_REPORT_FIELD) +
            sizeof (UINT32) * MaxUsagesCount
            );
    if (NewField == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    NewField->FieldIdx         = HidReport->FieldCount++;
    NewField->ReportFlag       = ReportFlag;
    NewField->ReportOffset     = Offset;
    NewField->ReportType       = ReportType;
    NewField->ReportSize       = Parser->Global.ReportSize;
    NewField->ReportCount      = Parser->Global.ReportCount;

    NewField->LogicMin         = Parser->Global.LogicMin;
    NewField->LogicMax         = Parser->Global.LogicMax;
    NewField->PhysicalMin      = Parser->Global.PhysicalMin;
    NewField->PhysicalMax      = Parser->Global.PhysicalMax;
    NewField->UnitExponent     = Parser->Global.UnitExponent;
    NewField->Unit             = Parser->Global.Unit;

    NewField->MaxUsage         = MaxUsagesCount;
    NewField->Usage            = (UINT32*)(NewField + 1);

    for (Index = 0; Index < MaxUsagesCount; Index++) {
        //
        // check UsageMax or UsageIndex
        //
        if (Parser->Local.UsageMax != 0) {
            UsageId = Parser->Local.UsageMin + Index;
        } else if (Parser->Local.UsageIndex != 0) {
            UsageId = Parser->Local.Usage[Index];
        }
        NewField->Usage[Index] = SET_USAGE (Parser->Global.UsagePage, UsageId);
    }

    HidReport->Fields[NewField->FieldIdx] = NewField;

    return EFI_SUCCESS;
}

/**

    Initial the collection layer and collection type.

    @param[in]  Parser              A pointer to points HID_PARSER instance.
    @param[in]  ColType             Collection type (Application, Logical, Physical)

    @retval EFI_SUCCESS             Open Success
    @retval EFI_OUT_OF_RESOURCES    HID collection stack overflow.

**/
STATIC
EFI_STATUS
HidBeginCollection (
    IN        HID_PARSER              *Parser,
    IN        UINT8                   ColType
    )
{
    UINT32              CollectionStackPtr;

    if (Parser->CollectionStackPtr == HID_COLLECTION_STACK_SIZE) {
        DEBUG((DEBUG_INFO, "Hid collection stack overflow\n"));
        return EFI_OUT_OF_RESOURCES;
    }

    CollectionStackPtr = Parser->CollectionStackPtr;
    Parser->CollectionStack[CollectionStackPtr].Type  = ColType;
    Parser->CollectionStack[CollectionStackPtr].Usage = SET_USAGE (Parser->Global.UsagePage, Parser->Local.Usage[0]);
    Parser->CollectionStackPtr++;

    return EFI_SUCCESS;
}

/**

    To check the HID collection is paired.

    @param[in]  Parser              A pointer to points HID_PARSER instance.

    @retval EFI_SUCCESS             Close Success
    @retval EFI_INVALID_PARAMETER   HID collection stack underflow.

**/
STATIC
EFI_STATUS
HidEndCollection (
    IN        HID_PARSER              *Parser
    )
{
    if (Parser->CollectionStackPtr == 0) {
        DEBUG((DEBUG_INFO, "Hid collection statck underflow\n"));
        return EFI_INVALID_PARAMETER;
    }
    Parser->CollectionStackPtr--;
    return EFI_SUCCESS;
}


/**
    Parse the main item

    @param  HID_PARSER      Pointer to hid parser inforamtion
    @param  HidItem            Pointer to report descriptor item

    @retval EFI_SUCCESS     Parse successfully

**/
STATIC
EFI_STATUS
ProcessHidMainItem (
    IN        HID_PARSER              *Parser,
    IN        HID_ITEM                *HidItem
    )
{
    EFI_STATUS   Status;
    UINT32       Data;

    Data = GetHidItemUnsignedData(HidItem);

    switch (HidItem->Tag) {
        case HID_MAIN_ITEM_TAG_INPUT:
            Status = HidAddField (Parser, INPUT_REPORT, Data);
            break;

        case HID_MAIN_ITEM_TAG_OUTPUT:
            Status = HidAddField (Parser, OUTPUT_REPORT, Data);
            break;

        case HID_MAIN_ITEM_TAG_FEATURE:
            Status = HidAddField (Parser, FEATURE_REPORT, Data);
            break;

        case HID_MAIN_ITEM_TAG_BEGIN_COLLECTION:
            Status = HidBeginCollection (Parser, Data & 0xFF);
            break;

        case HID_MAIN_ITEM_TAG_END_COLLECTION:
            Status = HidEndCollection (Parser);
            break;
    }

    //
    // Zeor the local parameter.
    //
    SetMem(&Parser->Local, sizeof (Parser->Local), 0);

    return Status;
}

/**
    Parse the global item

    @param  HID_PARSER      Pointer to hid parser inforamtion
    @param  HidItem         Pointer to report descriptor item

    @retval EFI_SUCCESS     Parse successfully
    @retval EFI_OUT_OF_RESOURCES   Global stack unbalanced.

**/
STATIC
EFI_STATUS
ProcessHidGlobalItem (
    IN        HID_PARSER              *Parser,
    IN        HID_ITEM                *HidItem
    )
{
    switch (HidItem->Tag) {
        case HID_GLOBAL_ITEM_TAG_USAGE_PAGE:
            Parser->Global.UsagePage = GetHidItemSignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_LOGICAL_MINIMUM:
            Parser->Global.LogicMin = GetHidItemSignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_LOGICAL_MAXIMUM:
            Parser->Global.LogicMax = GetHidItemSignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_PHYSICAL_MINIMUM:
            Parser->Global.PhysicalMin = GetHidItemSignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_PHYSICAL_MAXIMUM:
            Parser->Global.PhysicalMax = GetHidItemSignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_UNIT_EXPONENT:
            Parser->Global.UnitExponent = GetHidItemUnsignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_UNIT:
            Parser->Global.Unit = GetHidItemUnsignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_REPORT_SIZE:
            Parser->Global.ReportSize = GetHidItemSignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_REPORT_ID:
            Parser->Global.ReportId = GetHidItemUnsignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_REPORT_COUNT:
            Parser->Global.ReportCount = GetHidItemUnsignedData(HidItem);
            break;

        case HID_GLOBAL_ITEM_TAG_PUSH:
            if (Parser->GlobalStackPtr == HID_GLOBAL_STACK_SIZE) {
                DEBUG((DEBUG_INFO, "Hid parser Global stack overfolw\n"));
                return EFI_OUT_OF_RESOURCES;
            }

            CopyMem (
                    &Parser->GlobalStack[Parser->GlobalStackPtr],
                    &Parser->Global,
                    sizeof(HID_GLOBAL)
                    );
            Parser->GlobalStackPtr++;
            break;

        case HID_GLOBAL_ITEM_TAG_POP:
            if (Parser->GlobalStackPtr == 0) {
                DEBUG((DEBUG_INFO, "Hid parser Global stack underfolw\n"));
                return EFI_OUT_OF_RESOURCES;
            }

            Parser->GlobalStackPtr--;
            CopyMem (
                    &Parser->Global,
                    &Parser->GlobalStack[Parser->GlobalStackPtr],
                    sizeof(HID_GLOBAL)
                    );
            break;
    }

    return EFI_SUCCESS;
}

/**
    Parse the local item

    @param  HID_PARSER      Pointer to hid parser inforamtion
    @param  HidItem            Pointer to report descriptor item

    @retval EFI_SUCCESS     Parse successfully

**/
STATIC
EFI_STATUS
ProcessHidLocalItem (
    IN        HID_PARSER              *Parser,
    IN        HID_ITEM                *HidItem
    )
{
    switch (HidItem->Tag) {
        case HID_LOCAL_ITEM_TAG_USAGE:
            Parser->Local.Usage[Parser->Local.UsageIndex] = GetHidItemUnsignedData(HidItem);
            Parser->Local.UsageIndex++;
            break;

        case HID_LOCAL_ITEM_TAG_USAGE_MINIMUM:
            Parser->Local.UsageMin = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_USAGE_MAXIMUM:
            Parser->Local.UsageMax = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_DESIGNATOR_INDEX:
            Parser->Local.DesignatorIndex = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_DESIGNATOR_MINIMUM:
            Parser->Local.DesignatorMin = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_DESIGNATOR_MAXIMUM:
            Parser->Local.DesignatorMax = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_STRING_INDEX:
            Parser->Local.StringIndex = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_STRING_MINIMUM:
            Parser->Local.StringMin = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_STRING_MAXIMUM:
            Parser->Local.StringMax = GetHidItemUnsignedData(HidItem);
            break;

        case HID_LOCAL_ITEM_TAG_DELIMITER:
            Parser->Local.Delimiter = GetHidItemUnsignedData(HidItem);
            break;
    }

    return EFI_SUCCESS;
}

/**
    Parse the reserved item

    @param  HID_PARSER      Pointer to hid parser inforamtion
    @param  HidItem            Pointer to report descriptor item

    @retval EFI_SUCCESS     Parse successfully

**/
STATIC
EFI_STATUS
ProcessHidReservedItem (
    IN        HID_PARSER              *Parser,
    IN        HID_ITEM                *HidItem
    )
{
    return EFI_SUCCESS;
}

/**
    Parse the report descriptor
    @param  ReportDescriptor        Pointer to hid report descriptor
    @param  ReportLength            Length of report descriptor
    @param  HidReportList           Enumerate the Hid report

    @retval EFI_SUCCESS             HID parser success.
    @retval EFI_INVALID_PARAMETER   Failed to parser HID report.
    @retval EFI_OUT_OF_RESOURCES    Failed to allocate HID_PARSER instance.

**/
EFI_STATUS
EFIAPI
AmiHidParseReportDescriptor (
    IN        UINT8               *ReportDescriptor,
    IN        UINTN               ReportLength,
    IN OUT    HID_REPORT_LIST     *HidReportList
    )
{
    EFI_STATUS              Status  = EFI_SUCCESS;
    HID_PARSER              Parser;
    HID_ITEM                HidItem;
    UINTN                   RptTypeIdx;
    UINT8                   *DescriptorStart;
    UINT8                   *DescriptorEnd;

    DescriptorStart = ReportDescriptor;
    DescriptorEnd   = ReportDescriptor + ReportLength;

    SetMem (&Parser, sizeof (HID_PARSER), 0);
    Parser.HidReportList = HidReportList;
    for (RptTypeIdx = 0; RptTypeIdx < HID_REPORT_TYPES_MAX; RptTypeIdx++) {
        InitializeListHead(&HidReportList->ReportList[RptTypeIdx]);
    }

    while ((DescriptorStart = GetNextHidItem (DescriptorStart, DescriptorEnd, &HidItem)) != NULL) {

        if (HidItem.Format != HID_ITEM_FORMAT_SHORT) {
            DEBUG((DEBUG_INFO, "Hid long global item not supported.\n"));
            return EFI_UNSUPPORTED;
        }

        switch (HidItem.Type) {
            case HID_ITEM_TYPE_MAIN:
                Status = ProcessHidMainItem (&Parser, &HidItem);
                break;

            case HID_ITEM_TYPE_GLOBAL:
                Status = ProcessHidGlobalItem (&Parser, &HidItem);
                break;

            case HID_ITEM_TYPE_LOCAL:
                Status = ProcessHidLocalItem (&Parser, &HidItem);
                break;

            case HID_ITEM_TYPE_RESERVED:
                Status = ProcessHidReservedItem (&Parser, &HidItem);
                break;
        }

        if (EFI_ERROR(Status)) {
            return Status;
        }
    }

    return Status;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
