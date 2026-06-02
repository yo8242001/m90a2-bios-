/** @file
  This file contains internal Fusa test result reporting
  routines for Fusa lib usage

@copyright
  INTEL CONFIDENTIAL
  Copyright 2019 - 2020 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification Reference:
**/
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include "PeiFusaResultReportingLib.h"

/**
  Calculate CRC32 value of a buffer.

  @param[in] *pBuffer   - input buffer for the CRC32 calculation
  @param[in] Len        - lenght of the buffer to be
        CRC32-calculated
  @param[in] InitVal    - init value use for the CRC32
        calculation

  @retval calculated CRC32 value
**/
STATIC
UINT32
AsmCrc32Calc (
  IN UINT8 *pBuffer,
  IN UINT32 Len,
  IN UINT32 InitVal
  )
{
  _asm {
          mov eax, InitVal
          mov ecx, Len
          mov edx, pBuffer
          shr ecx, 2
        crc_loop1:
          Crc32 eax, dword ptr [edx]
          add edx, 4
          dec ecx
          jne crc_loop1
  }
}

/**
  Generates crc32 for reporting structure except for the last 4
  bytes. It uses IA instruction crc32 for the calculation which
  implies its polynomial is 0x11EDC6F41. It uses 0xffffffff as
  initial value. The final CRC32 value is not negated.

  @note it expects FUSA_TEST_RESULT structure size to be
        multiple of 4

  @param[in, out] pFusaTestResult - summarized reporting
  structure for the whole test

  @retval FusaNoError - if succeed
  @retval FusaInvalidParam - if pStlResult is NULL
**/
STATIC
FUSA_LIB_STATUS
GenerateCrc(
  IN FUSA_TEST_RESULT * const pFusaTestResult
  )
{
  FUSA_LIB_STATUS LibStatus;
  ASSERT ((sizeof(FUSA_TEST_RESULT) & 0x3) == 0); /*expect size to be multiple of 4*/

  if (NULL != pFusaTestResult) {
    pFusaTestResult->Crc32  = AsmCrc32Calc (
                                (UINT8 *)pFusaTestResult,
                                sizeof(FUSA_TEST_RESULT)-4,
                                0xffffffffU
                                );
    LibStatus = FusaNoError;
  } else {
    LibStatus = FusaInvalidParam;
  }

  return LibStatus;
}

/**
  Initializes the test result structure with default values
  beside the dedicated TestNumber and TotalChecks

  @param[in] TestNumber - unique id assigned to a specific test
  @param[in] TotalNumberOfChecks - total number of checks for
        the test
  @param[in,out] pFusaTestResult - summarized reporting
    structure for the whole test

  @retval FusaNoError - if succeed
  @retval FusaInvalidParam - if pFusaTestResult is NULL
  @retval FusaInternalError - if TotalNumberOfChecks is 0 or
           > sizeof(CheckResults)
**/
FUSA_LIB_STATUS
InitializeResults(
  IN FUSA_TEST_NUMBER TestNumber,
  IN UINT32 TotalNumberOfChecks,
  IN FUSA_TEST_RESULT *pFusaTestResult
  )
{
  FUSA_LIB_STATUS LibStatus;

  if ((0U == TotalNumberOfChecks)
      || (TotalNumberOfChecks > sizeof(pFusaTestResult->CheckResults))
     )
  {
    //Either totalNumberOfChecks is 0 or exceed the size of CheckResults[]
    LibStatus = FusaInternalError;
  }
  else if (NULL != pFusaTestResult)
  {
    UINT8 i;

    pFusaTestResult->TestNumber = (UINT32) TestNumber;
    pFusaTestResult->TotalChecks = TotalNumberOfChecks;

    pFusaTestResult->TestResult = FUSA_TEST_NOTRUN;

    for (i = 0U; i < sizeof(pFusaTestResult->CheckResults); i++) {
      pFusaTestResult->CheckResults[i] = FUSA_TEST_NOTRUN;
    }

    LibStatus = FusaNoError;
  } else {
    LibStatus = FusaInvalidParam;
  }

  return LibStatus;
}

/**
  Updates the reporting structure with check result.
  Will need to be called after every check is done.

  @note It is expected that for every test, InitializeResults()
        routine has called once before the first call to this
        routine.

  @param[in] TestCheckVal - result of executing a check
  @param[in]  CheckNum - check number for subtest
  @param[in,out] pFusaTestResult - summarized reporting
  structure for the whole test

  @retval FusaNoError - if succeed
  @retval FusaInvalidParam - if pFusaTestResult is NULL
  @retval FusalInternalError - if CheckNum >=
          pFusaTestResult->TotalChecks or
          pFusaTestResult->CheckResults[CheckNum] has been used
          before or not been initialized
**/
FUSA_LIB_STATUS
UpdateResults(
  IN UINT8 TestCheckVal,
  IN UINT8 CheckNum,
  IN OUT FUSA_TEST_RESULT *pFusaTestResult
  )
{
  FUSA_LIB_STATUS LibStatus;

  if (NULL != pFusaTestResult) {
    if (((UINT32) CheckNum < pFusaTestResult->TotalChecks)
        &&  (FUSA_TEST_NOTRUN == pFusaTestResult->CheckResults[CheckNum])
       )
    {
      pFusaTestResult->CheckResults[CheckNum] = TestCheckVal;

      if ((FUSA_TEST_FAIL != pFusaTestResult->TestResult)
          && (FUSA_TEST_DEVICE_NOTAVAILABLE != pFusaTestResult->TestResult))
      {
        pFusaTestResult->TestResult = (pFusaTestResult->CheckResults)[CheckNum];
      }

      LibStatus = FusaNoError;
    } else {
      //Either checkNum exceed the TotalChecks or the checkResults[CheckNum] is not init or used more than once
      LibStatus = FusaInternalError;
    }
  } else {
    LibStatus = FusaInvalidParam;
  }

  return LibStatus;
}

/**
 * Map TestResult to its matching string for FuSa test
 *
 * @param[in] TestResult
 *
 * @return matching string in related to the TestResult value
 */
STATIC
CHAR8*
TestResultString (
  IN UINT8 TestResult
  )
{
  STATIC char ResultString[][15] = {
    "TEST_DEV_NA",
    "TEST_NOTRUN",
    "TEST_FAIL",
    "TEST_PASS",
    "Illegal state"
    } ;

  UINT32 ResultIndex;
  switch (TestResult) {
    case FUSA_TEST_DEVICE_NOTAVAILABLE:
      ResultIndex = 0;
      break;
    case FUSA_TEST_NOTRUN:
      ResultIndex = 1;
      break;
    case FUSA_TEST_FAIL:
      ResultIndex = 2;
      break;
    case FUSA_TEST_PASS:
      ResultIndex = 3;
      break;
    default:
      ResultIndex = 4;
      break;
  }
  return &(ResultString[ResultIndex][0]);
}

/**
  Dump Fusa test result for debug purpose. Does nothing in
  release build.

  @param[in] pFusaTestResult - pointer to the result buffer to
        be dumped
**/
VOID
DumpResults(
  IN FUSA_TEST_RESULT *pFusaTestResult
  )
{
  DEBUG ((DEBUG_INFO, "Test number = %d \n", pFusaTestResult->TestNumber));
  DEBUG ((DEBUG_INFO, "Test result = %s \n", TestResultString(pFusaTestResult->TestResult)));
  DEBUG ((DEBUG_INFO, "Total checks = %d \n", pFusaTestResult->TotalChecks));
  for (UINT32 i = 0; i < pFusaTestResult->TotalChecks; i++) {
    DEBUG ((DEBUG_INFO, "  Check#%d result = %s\n", i, TestResultString(pFusaTestResult->CheckResults[i])));
  }
}

/**
  Wraps the calling to FusaTest with the generic Fusa test
  result reporting flow.

  @param[in] FusaTest - function pointer to the test. NULL
        implies FUSA_TEST_DEVICE_NOTAVAILABLE conditon
  @param[in] TestNum - test number assigned to the test
  @param[in] TotalNumberOfChecks - total number of checks for
        the test
  @param[in,out] pFusaTestResult - summarized reporting
    structure for the whole test

  @retval FusaNoError - if succeed
  @retval FusaInvalidParam - if pFusaTestResult is NULL
  @retval FusaInternalError - if error caused by internal
          implementation or defensive programming path taken

**/
FUSA_LIB_STATUS
FusaTestAndReporting (
  IN FUSA_TEST_FUNC FusaTest,
  IN FUSA_TEST_NUMBER TestNum,
  IN UINT32 TotalNumberOfChecks,
  IN FUSA_TEST_RESULT *pFusaTestResult
  )
{
  FUSA_LIB_STATUS LibStatus;
  LibStatus = InitializeResults (TestNum, TotalNumberOfChecks, pFusaTestResult);

  if (FusaNoError == LibStatus) {
    if (NULL == FusaTest) {//Used to imply target device not available
      pFusaTestResult->TestResult = FUSA_TEST_DEVICE_NOTAVAILABLE;
    } else {
       LibStatus = FusaTest (pFusaTestResult);
    }
  }

  if (FusaNoError == LibStatus) {
    LibStatus = GenerateCrc (pFusaTestResult);
  }

  return LibStatus;
}

