#ifndef	_helper_user_
#define	_helper_user_

/* Module helper */

#include <string.h>
#include <mach/ndr.h>
#include <mach/boolean.h>
#include <mach/kern_return.h>
#include <mach/notify.h>
#include <mach/mach_types.h>
#include <mach/message.h>
#include <mach/mig_errors.h>
#include <mach/port.h>
	
/* BEGIN VOUCHER CODE */

#ifndef KERNEL
#if defined(__has_include)
#if __has_include(<mach/mig_voucher_support.h>)
#ifndef USING_VOUCHERS
#define USING_VOUCHERS
#endif
#ifndef __VOUCHER_FORWARD_TYPE_DECLS__
#define __VOUCHER_FORWARD_TYPE_DECLS__
#ifdef __cplusplus
extern "C" {
#endif
	extern boolean_t voucher_mach_msg_set(mach_msg_header_t *msg) __attribute__((weak_import));
#ifdef __cplusplus
}
#endif
#endif // __VOUCHER_FORWARD_TYPE_DECLS__
#endif // __has_include(<mach/mach_voucher_types.h>)
#endif // __has_include
#endif // !KERNEL
	
/* END VOUCHER CODE */

	
/* BEGIN MIG_STRNCPY_ZEROFILL CODE */

#if defined(__has_include)
#if __has_include(<mach/mig_strncpy_zerofill_support.h>)
#ifndef USING_MIG_STRNCPY_ZEROFILL
#define USING_MIG_STRNCPY_ZEROFILL
#endif
#ifndef __MIG_STRNCPY_ZEROFILL_FORWARD_TYPE_DECLS__
#define __MIG_STRNCPY_ZEROFILL_FORWARD_TYPE_DECLS__
#ifdef __cplusplus
extern "C" {
#endif
	extern int mig_strncpy_zerofill(char *dest, const char *src, int len) __attribute__((weak_import));
#ifdef __cplusplus
}
#endif
#endif /* __MIG_STRNCPY_ZEROFILL_FORWARD_TYPE_DECLS__ */
#endif /* __has_include(<mach/mig_strncpy_zerofill_support.h>) */
#endif /* __has_include */
	
/* END MIG_STRNCPY_ZEROFILL CODE */


#ifdef AUTOTEST
#ifndef FUNCTION_PTR_T
#define FUNCTION_PTR_T
typedef void (*function_ptr_t)(mach_port_t, char *, mach_msg_type_number_t);
typedef struct {
        char            *name;
        function_ptr_t  function;
} function_table_entry;
typedef function_table_entry   *function_table_t;
#endif /* FUNCTION_PTR_T */
#endif /* AUTOTEST */

#ifndef	helper_MSG_COUNT
#define	helper_MSG_COUNT	2
#endif	/* helper_MSG_COUNT */

#include <mach/std_types.h>
#include <mach/mig.h>
#include <mach/mig.h>
#include <mach/mach_types.h>
#include "helper_types.h"

#ifdef __BeforeMigUserHeader
__BeforeMigUserHeader
#endif /* __BeforeMigUserHeader */

#include <sys/cdefs.h>
__BEGIN_DECLS


/* Routine helperinit */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t helperinit
(
	mach_port_t server,
	mach_port_t *session,
	uint32_t *status
);

/* Routine helperexec */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t helperexec
(
	mach_port_t server,
	uint32_t msgID,
	xmlData_t data,
	mach_msg_type_number_t dataCnt,
	xmlData_t trace,
	mach_msg_type_number_t traceCnt,
	uint32_t *status,
	xmlDataOut_t *reply,
	mach_msg_type_number_t *replyCnt
);

__END_DECLS

/********************** Caution **************************/
/* The following data types should be used to calculate  */
/* maximum message sizes only. The actual message may be */
/* smaller, and the position of the arguments within the */
/* message layout may vary from what is presented here.  */
/* For example, if any of the arguments are variable-    */
/* sized, and less than the maximum is sent, the data    */
/* will be packed tight in the actual message to reduce  */
/* the presence of holes.                                */
/********************** Caution **************************/

/* typedefs for all requests */

#ifndef __Request__helper_subsystem__defined
#define __Request__helper_subsystem__defined

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__helperinit_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		/* start of the kernel processed data */
		mach_msg_body_t msgh_body;
		mach_msg_ool_descriptor_t data;
		mach_msg_ool_descriptor_t trace;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		uint32_t msgID;
		mach_msg_type_number_t dataCnt;
		mach_msg_type_number_t traceCnt;
	} __Request__helperexec_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Request__helper_subsystem__defined */

/* union of all requests */

#ifndef __RequestUnion__helper_subsystem__defined
#define __RequestUnion__helper_subsystem__defined
union __RequestUnion__helper_subsystem {
	__Request__helperinit_t Request_helperinit;
	__Request__helperexec_t Request_helperexec;
};
#endif /* !__RequestUnion__helper_subsystem__defined */
/* typedefs for all replies */

#ifndef __Reply__helper_subsystem__defined
#define __Reply__helper_subsystem__defined

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		/* start of the kernel processed data */
		mach_msg_body_t msgh_body;
		mach_msg_port_descriptor_t session;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		uint32_t status;
	} __Reply__helperinit_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		/* start of the kernel processed data */
		mach_msg_body_t msgh_body;
		mach_msg_ool_descriptor_t reply;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		uint32_t status;
		mach_msg_type_number_t replyCnt;
	} __Reply__helperexec_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Reply__helper_subsystem__defined */

/* union of all replies */

#ifndef __ReplyUnion__helper_subsystem__defined
#define __ReplyUnion__helper_subsystem__defined
union __ReplyUnion__helper_subsystem {
	__Reply__helperinit_t Reply_helperinit;
	__Reply__helperexec_t Reply_helperexec;
};
#endif /* !__RequestUnion__helper_subsystem__defined */

#ifndef subsystem_to_name_map_helper
#define subsystem_to_name_map_helper \
    { "helperinit", 22000 },\
    { "helperexec", 22001 }
#endif

#ifdef __AfterMigUserHeader
__AfterMigUserHeader
#endif /* __AfterMigUserHeader */

#endif	 /* _helper_user_ */
