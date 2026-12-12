#ifndef	_config_server_
#define	_config_server_

/* Module config */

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

#ifndef	config_MSG_COUNT
#define	config_MSG_COUNT	30
#endif	/* config_MSG_COUNT */

#include <mach/std_types.h>
#include <mach/mig.h>
#include <mach/mig.h>
#include <mach/mach_types.h>
#include "config_types.h"

#ifdef __BeforeMigServerHeader
__BeforeMigServerHeader
#endif /* __BeforeMigServerHeader */

#ifndef MIG_SERVER_ROUTINE
#define MIG_SERVER_ROUTINE
#endif


/* Routine configopen */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configopen
(
	mach_port_t server,
	xmlData_t name,
	mach_msg_type_number_t nameCnt,
	xmlData_t options,
	mach_msg_type_number_t optionsCnt,
	mach_port_t *session,
	int *status,
	audit_token_t audit_token
);

/* Routine configlist */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configlist
(
	mach_port_t server,
	xmlData_t xmlData,
	mach_msg_type_number_t xmlDataCnt,
	int isRegex,
	xmlDataOut_t *list,
	mach_msg_type_number_t *listCnt,
	int *status,
	audit_token_t audit_token
);

/* Routine configadd */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configadd
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	xmlData_t data,
	mach_msg_type_number_t dataCnt,
	int *newInstance,
	int *status,
	audit_token_t audit_token
);

/* Routine configget */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configget
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	xmlDataOut_t *data,
	mach_msg_type_number_t *dataCnt,
	int *newInstance,
	int *status,
	audit_token_t audit_token
);

/* Routine configset */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configset
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	xmlData_t data,
	mach_msg_type_number_t dataCnt,
	int instance,
	int *newInstance,
	int *status,
	audit_token_t audit_token
);

/* Routine configremove */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configremove
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	int *status,
	audit_token_t audit_token
);

/* Routine configadd_s */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configadd_s
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	xmlData_t data,
	mach_msg_type_number_t dataCnt,
	int *newInstance,
	int *status
);

/* Routine confignotify */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _confignotify
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	int *status,
	audit_token_t audit_token
);

/* Routine configget_m */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configget_m
(
	mach_port_t server,
	xmlData_t keys,
	mach_msg_type_number_t keysCnt,
	xmlData_t patterns,
	mach_msg_type_number_t patternsCnt,
	xmlDataOut_t *data,
	mach_msg_type_number_t *dataCnt,
	int *status,
	audit_token_t audit_token
);

/* Routine configset_m */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _configset_m
(
	mach_port_t server,
	xmlData_t data,
	mach_msg_type_number_t dataCnt,
	xmlData_t remove,
	mach_msg_type_number_t removeCnt,
	xmlData_t notify,
	mach_msg_type_number_t notifyCnt,
	int *status,
	audit_token_t audit_token
);

/* Routine notifyadd */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _notifyadd
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	int isRegex,
	int *status
);

/* Routine notifyremove */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _notifyremove
(
	mach_port_t server,
	xmlData_t key,
	mach_msg_type_number_t keyCnt,
	int isRegex,
	int *status
);

/* Routine notifychanges */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _notifychanges
(
	mach_port_t server,
	xmlDataOut_t *list,
	mach_msg_type_number_t *listCnt,
	int *status
);

/* Routine notifyviaport */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _notifyviaport
(
	mach_port_t server,
	mach_port_t port,
	mach_msg_id_t msgid,
	int *status
);

/* Routine notifycancel */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _notifycancel
(
	mach_port_t server,
	int *status
);

/* Routine notifyset */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _notifyset
(
	mach_port_t server,
	xmlData_t keys,
	mach_msg_type_number_t keysCnt,
	xmlData_t patterns,
	mach_msg_type_number_t patternsCnt,
	int *status
);

/* Routine notifyviafd */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _notifyviafd
(
	mach_port_t server,
	mach_port_t fileport,
	int identifier,
	int *status
);

/* Routine snapshot */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t _snapshot
(
	mach_port_t server,
	int *status,
	audit_token_t audit_token
);

#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
boolean_t config_server(
		mach_msg_header_t *InHeadP,
		mach_msg_header_t *OutHeadP);

#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
mig_routine_t config_server_routine(
		mach_msg_header_t *InHeadP);


/* Description of this subsystem, for use in direct RPC */
extern const struct _config_subsystem {
	mig_server_routine_t	server;	/* Server routine */
	mach_msg_id_t	start;	/* Min routine number */
	mach_msg_id_t	end;	/* Max routine number + 1 */
	unsigned int	maxsize;	/* Max msg size */
	vm_address_t	reserved;	/* Reserved */
	struct routine_descriptor	/*Array of routine descriptors */
		routine[30];
} _config_subsystem;

/* typedefs for all requests */

#ifndef __Request__config_subsystem__defined
#define __Request__config_subsystem__defined

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		/* start of the kernel processed data */
		mach_msg_body_t msgh_body;
		mach_msg_ool_descriptor_t name;
		mach_msg_ool_descriptor_t options;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t nameCnt;
		mach_msg_type_number_t optionsCnt;
	} __Request__configopen_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t xmlData;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t xmlDataCnt;
		int isRegex;
	} __Request__configlist_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		mach_msg_ool_descriptor_t data;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
		mach_msg_type_number_t dataCnt;
	} __Request__configadd_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
	} __Request__configget_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		mach_msg_ool_descriptor_t data;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
		mach_msg_type_number_t dataCnt;
		int instance;
	} __Request__configset_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
	} __Request__configremove_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		mach_msg_ool_descriptor_t data;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
		mach_msg_type_number_t dataCnt;
	} __Request__configadd_s_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
	} __Request__confignotify_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t keys;
		mach_msg_ool_descriptor_t patterns;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keysCnt;
		mach_msg_type_number_t patternsCnt;
	} __Request__configget_m_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t remove;
		mach_msg_ool_descriptor_t notify;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t dataCnt;
		mach_msg_type_number_t removeCnt;
		mach_msg_type_number_t notifyCnt;
	} __Request__configset_m_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
		int isRegex;
	} __Request__notifyadd_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t key;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keyCnt;
		int isRegex;
	} __Request__notifyremove_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__notifychanges_t __attribute__((unused));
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
		mach_msg_port_descriptor_t port;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_id_t msgid;
	} __Request__notifyviaport_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__notifycancel_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t keys;
		mach_msg_ool_descriptor_t patterns;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t keysCnt;
		mach_msg_type_number_t patternsCnt;
	} __Request__notifyset_t __attribute__((unused));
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
		mach_msg_port_descriptor_t fileport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		int identifier;
	} __Request__notifyviafd_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__snapshot_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Request__config_subsystem__defined */


/* union of all requests */

#ifndef __RequestUnion___config_subsystem__defined
#define __RequestUnion___config_subsystem__defined
union __RequestUnion___config_subsystem {
	__Request__configopen_t Request_configopen;
	__Request__configlist_t Request_configlist;
	__Request__configadd_t Request_configadd;
	__Request__configget_t Request_configget;
	__Request__configset_t Request_configset;
	__Request__configremove_t Request_configremove;
	__Request__configadd_s_t Request_configadd_s;
	__Request__confignotify_t Request_confignotify;
	__Request__configget_m_t Request_configget_m;
	__Request__configset_m_t Request_configset_m;
	__Request__notifyadd_t Request_notifyadd;
	__Request__notifyremove_t Request_notifyremove;
	__Request__notifychanges_t Request_notifychanges;
	__Request__notifyviaport_t Request_notifyviaport;
	__Request__notifycancel_t Request_notifycancel;
	__Request__notifyset_t Request_notifyset;
	__Request__notifyviafd_t Request_notifyviafd;
	__Request__snapshot_t Request_snapshot;
};
#endif /* __RequestUnion___config_subsystem__defined */
/* typedefs for all replies */

#ifndef __Reply__config_subsystem__defined
#define __Reply__config_subsystem__defined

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
		int status;
	} __Reply__configopen_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t list;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t listCnt;
		int status;
	} __Reply__configlist_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int newInstance;
		int status;
	} __Reply__configadd_t __attribute__((unused));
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
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t dataCnt;
		int newInstance;
		int status;
	} __Reply__configget_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int newInstance;
		int status;
	} __Reply__configset_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__configremove_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int newInstance;
		int status;
	} __Reply__configadd_s_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__confignotify_t __attribute__((unused));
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
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t dataCnt;
		int status;
	} __Reply__configget_m_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__configset_m_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__notifyadd_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__notifyremove_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t list;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t listCnt;
		int status;
	} __Reply__notifychanges_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__notifyviaport_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__notifycancel_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__notifyset_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__notifyviafd_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		kern_return_t RetCode;
		int status;
	} __Reply__snapshot_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Reply__config_subsystem__defined */


/* union of all replies */

#ifndef __ReplyUnion___config_subsystem__defined
#define __ReplyUnion___config_subsystem__defined
union __ReplyUnion___config_subsystem {
	__Reply__configopen_t Reply_configopen;
	__Reply__configlist_t Reply_configlist;
	__Reply__configadd_t Reply_configadd;
	__Reply__configget_t Reply_configget;
	__Reply__configset_t Reply_configset;
	__Reply__configremove_t Reply_configremove;
	__Reply__configadd_s_t Reply_configadd_s;
	__Reply__confignotify_t Reply_confignotify;
	__Reply__configget_m_t Reply_configget_m;
	__Reply__configset_m_t Reply_configset_m;
	__Reply__notifyadd_t Reply_notifyadd;
	__Reply__notifyremove_t Reply_notifyremove;
	__Reply__notifychanges_t Reply_notifychanges;
	__Reply__notifyviaport_t Reply_notifyviaport;
	__Reply__notifycancel_t Reply_notifycancel;
	__Reply__notifyset_t Reply_notifyset;
	__Reply__notifyviafd_t Reply_notifyviafd;
	__Reply__snapshot_t Reply_snapshot;
};
#endif /* __ReplyUnion___config_subsystem__defined */

#ifndef subsystem_to_name_map_config
#define subsystem_to_name_map_config \
    { "configopen", 20000 },\
    { "configlist", 20008 },\
    { "configadd", 20009 },\
    { "configget", 20010 },\
    { "configset", 20011 },\
    { "configremove", 20012 },\
    { "configadd_s", 20014 },\
    { "confignotify", 20015 },\
    { "configget_m", 20016 },\
    { "configset_m", 20017 },\
    { "notifyadd", 20018 },\
    { "notifyremove", 20019 },\
    { "notifychanges", 20020 },\
    { "notifyviaport", 20021 },\
    { "notifycancel", 20024 },\
    { "notifyset", 20025 },\
    { "notifyviafd", 20026 },\
    { "snapshot", 20029 }
#endif

#ifdef __AfterMigServerHeader
__AfterMigServerHeader
#endif /* __AfterMigServerHeader */

#endif	 /* _config_server_ */
