#include <CoreServices/CoreServices.h>
#include <AE/AEDataModel.h>
#include <HIToolbox/CarbonEvents.h>
#include <HIToolbox/HIObject.h>
#include <HIToolbox/HITheme.h>
#include <HIToolbox/Menus.h>
#include <string.h>

typedef ControlRef HIViewRef;
typedef UInt16 ThemeMenuType;
typedef CGSize HISize;
typedef struct HIThemeMenuItemDrawInfo HIThemeMenuItemDrawInfo;
typedef struct HIThemeTextInfo HIThemeTextInfo;



__attribute__((visibility("default"))) OSErr AESuspendTheCurrentEvent(const AppleEvent *theAppleEvent)
{
	(void)theAppleEvent;
	return errAEEventNotHandled;
}

__attribute__((visibility("default"))) OSErr AEResumeTheCurrentEvent(const AppleEvent *theAppleEvent, const AppleEvent *reply,
							 AEEventHandlerUPP dispatcher, SRefCon handlerRefcon)
{
	(void)theAppleEvent;
	(void)reply;
	(void)dispatcher;
	(void)handlerRefcon;
	return errAEEventNotHandled;
}








