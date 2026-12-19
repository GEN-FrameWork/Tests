/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_XWINDOWSWMIInterface.cpp
*
* @brief      DataIO unit tests for XWINDOWSWMIINTERFACE
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#ifdef WINDOWS

#include "XWINDOWSWMIInterface.h"
#include "XString.h"
#include "XVector.h"

#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef WINDOWS
namespace TEST_XWINDOWSWMIINTERFACE
{


static bool ReadEnabledAdapterMetrics(XWINDOWSWMIINTERFACE* wmiinterface, XVECTOR<int>* indexes, XVECTOR<int>* metrics)
{
  XWINDOWSWMIINTERFACE_RESULT* indexresult  = NULL;
  XWINDOWSWMIINTERFACE_RESULT* metricresult = NULL;
  bool                         status       = false;

  if(!wmiinterface || !indexes || !metrics) return false;

  indexes->DeleteAll();
  metrics->DeleteAll();

  indexresult  = wmiinterface->DoQuery(NL("SELECT * FROM Win32_NetworkAdapterConfiguration WHERE IPEnabled = True"), NL("Index"));
  metricresult = wmiinterface->DoQuery(NL("SELECT * FROM Win32_NetworkAdapterConfiguration WHERE IPEnabled = True"), NL("IPConnectionMetric"));

  if(indexresult && metricresult && (indexresult->GetError() == XWINDOWSWMIINTERFACE_ERROR_NONE) && (metricresult->GetError() == XWINDOWSWMIINTERFACE_ERROR_NONE))
    {
      if(indexresult->GetResultsString()->GetSize() && (indexresult->GetResultsString()->GetSize() == metricresult->GetResultsString()->GetSize()))
        {
          for(XDWORD c=0; c<indexresult->GetResultsString()->GetSize(); c++)
            {
              indexes->Add(indexresult->GetResultsString()->Get(c)->ConvertToInt());
              metrics->Add(metricresult->GetResultsString()->Get(c)->ConvertToInt());
            }

          status = true;
        }
    }

  if(indexresult)  GEN_DELETE indexresult;
  if(metricresult) GEN_DELETE metricresult;

  return status;
}


TEST(XWINDOWSWMIINTERFACE, SetMetricBuildsAdapterPathWithXString)
{
  XWINDOWSWMIINTERFACE wmiinterface;
  XVECTOR<int>         indexes;
  XVECTOR<int>         metrics;
  XVECTOR<int>         metricsafter;
  XVECTOR<int>         indexesafter;
  ASSERT_TRUE(wmiinterface.Ini());
  ASSERT_TRUE(ReadEnabledAdapterMetrics(&wmiinterface, &indexes, &metrics));
  ASSERT_GT(indexes.GetSize(), (XDWORD)0);

  wmiinterface.NetWorkInterfaceSetMetric(metrics.Get(0));

  ASSERT_TRUE(ReadEnabledAdapterMetrics(&wmiinterface, &indexesafter, &metricsafter));
  ASSERT_EQ(indexesafter.GetSize(), indexes.GetSize());
  ASSERT_EQ(metricsafter.GetSize(), metrics.GetSize());

  for(XDWORD c=0; c<indexes.GetSize(); c++)
    {
      EXPECT_EQ(indexesafter.Get(c), indexes.Get(c));
      EXPECT_EQ(metricsafter.Get(c), metrics.Get(c));
    }

  EXPECT_TRUE(wmiinterface.End());
}


}
#endif
#endif
