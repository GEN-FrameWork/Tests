/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIONotificationsManager.cpp
*
* @brief      DataIO unit tests for DIONOTIFICATIONSMANAGER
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

#if defined(DIO_ACTIVE) && defined(DIO_NOTIFICATIONS_MANAGER_ACTIVE)

#include "DIOFactory.h"
#include "DIONotificationsManager.h"
#include "XString.h"

#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(DIO_ACTIVE) && defined(DIO_NOTIFICATIONS_MANAGER_ACTIVE)
namespace TEST_DIONOTIFICATIONSMANAGER
{


TEST(DIONOTIFICATIONSMANAGER, ShowMessageFromXString)
{
  DIONOTIFICATIONSMANAGER* notificationmanager = GEN_DIOFACTORY.CreateNotificationsManager();
  ASSERT_NE(notificationmanager, (DIONOTIFICATIONSMANAGER*)NULL);

  XSTRING ownertitle;
  XSTRING appname;
  XSTRING message;

  ownertitle = _L("GEN.UnitTests.DataIO");
  appname    = _L("DataIO Unit Tests");
  message    = _L("GEN notification test");

  if(!notificationmanager->Ini(ownertitle.Get(), appname.Get()))
    {
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteNotificationsManager(notificationmanager));
      #ifdef LINUX
      GTEST_SKIP() << "Desktop notification service is not available";
      #else
      FAIL() << "Notifications manager initialization failed";
      #endif
    }

  DIONOTIFICATION notification;

  notification.Get_Title()->Set(appname);
  notification.Get_Message()->Set(message);

  EXPECT_TRUE(notificationmanager->Do(&notification));

  EXPECT_TRUE(notificationmanager->End());

  EXPECT_TRUE(GEN_DIOFACTORY.DeleteNotificationsManager(notificationmanager));
}


}
#endif
#endif
