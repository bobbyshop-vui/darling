#ifndef	_job_user_
#define	_job_user_

/* Module job */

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

#ifndef	job_MSG_COUNT
#define	job_MSG_COUNT	40
#endif	/* job_MSG_COUNT */

#include <mach/std_types.h>
#include <mach/mig.h>
#include <mach/mig.h>
#include <mach/mach_types.h>
#include "vproc.h"
#include "vproc_priv.h"
#include "vproc_internal.h"

#ifdef __BeforeMigUserHeader
__BeforeMigUserHeader
#endif /* __BeforeMigUserHeader */

#include <sys/cdefs.h>
__BEGIN_DECLS


/* Routine create_server */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_create_server
(
	vproc_mig_t j,
	cmd_t servercmd,
	uid_t serveruid,
	boolean_t ondemand,
	mach_port_t *serverport
);

/* Routine reboot2 */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_reboot2
(
	vproc_mig_t j,
	uint64_t flags
);

/* Routine check_in2 */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_check_in2
(
	vproc_mig_t j,
	name_t servicename,
	mach_port_t *serviceport,
	uuid_t instanceid,
	uint64_t flags
);

/* Routine register2 */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_register2
(
	vproc_mig_t j,
	name_t servicename,
	mach_port_t serviceport,
	uint64_t flags
);

/* Routine look_up2 */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_look_up2
(
	vproc_mig_t j,
	name_t servicename,
	mach_port_t *serviceport,
	audit_token_t *servercreds,
	pid_t targetpid,
	uuid_t instanceid,
	uint64_t flags
);

/* Routine send_signal */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_send_signal
(
	vproc_mig_t j,
	name_t label,
	integer_t sig
);

/* Routine parent */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_parent
(
	vproc_mig_t j,
	mach_port_t *parentport
);

/* Routine post_fork_ping */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_post_fork_ping
(
	vproc_mig_t j,
	task_t taskport,
	mach_port_t *asport
);

/* Routine info */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_info
(
	vproc_mig_t j,
	name_array_t *names,
	mach_msg_type_number_t *namesCnt,
	name_array_t *jobs,
	mach_msg_type_number_t *jobsCnt,
	bootstrap_status_array_t *actives,
	mach_msg_type_number_t *activesCnt,
	uint64_t flags
);

/* Routine subset */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_subset
(
	vproc_mig_t j,
	mach_port_t reqport,
	mach_port_t *subsetport
);

/* Routine take_subset */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_take_subset
(
	vproc_mig_t j,
	mach_port_t *reqport,
	mach_port_t *recvport,
	vm_offset_t *jobs,
	mach_msg_type_number_t *jobsCnt,
	mach_port_array_t *ports,
	mach_msg_type_number_t *portsCnt
);

/* Routine getsocket */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_getsocket
(
	vproc_mig_t j,
	name_t sockpath
);

/* Routine swap_integer */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_swap_integer
(
	vproc_mig_t j,
	vproc_gsk_t inkey,
	vproc_gsk_t outkey,
	int64_t inval,
	int64_t *outval
);

/* Routine log */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_log
(
	vproc_mig_t j,
	integer_t pri,
	integer_t err,
	logmsg_t message
);

/* Routine lookup_per_user_context */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_lookup_per_user_context
(
	vproc_mig_t j,
	uid_t uid,
	mach_port_t *userbport
);

/* Routine move_subset */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_move_subset
(
	vproc_mig_t j,
	mach_port_t targetport,
	name_t session,
	mach_port_t asport,
	uint64_t flags
);

/* Routine swap_complex */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_swap_complex
(
	vproc_mig_t j,
	vproc_gsk_t inkey,
	vproc_gsk_t outkey,
	vm_offset_t inval,
	mach_msg_type_number_t invalCnt,
	vm_offset_t *outval,
	mach_msg_type_number_t *outvalCnt
);

/* Routine log_drain */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_log_drain
(
	vproc_mig_t j,
	vm_offset_t *outval,
	mach_msg_type_number_t *outvalCnt
);

/* Routine log_forward */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_log_forward
(
	vproc_mig_t j,
	vm_offset_t inval,
	mach_msg_type_number_t invalCnt
);

/* Routine kickstart */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_kickstart
(
	vproc_mig_t j,
	name_t label,
	pid_t *pid,
	natural_t flags
);

/* Routine lookup_children */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_lookup_children
(
	vproc_mig_t j,
	mach_port_array_t *childports,
	mach_msg_type_number_t *childportsCnt,
	name_array_t *childnames,
	mach_msg_type_number_t *childnamesCnt,
	bootstrap_property_array_t *childprops,
	mach_msg_type_number_t *childpropsCnt
);

/* Routine switch_to_session */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_switch_to_session
(
	vproc_mig_t j,
	mach_port_t reqport,
	name_t session,
	mach_port_t asport,
	mach_port_t *newbsport
);

/* Routine pid_is_managed */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_pid_is_managed
(
	vproc_mig_t j,
	pid_t pid,
	boolean_t *managed
);

/* Routine port_for_label */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_port_for_label
(
	vproc_mig_t j,
	name_t label,
	mach_port_t *jport
);

/* Routine init_session */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_init_session
(
	vproc_mig_t j,
	name_t session,
	mach_port_t asport
);

/* Routine set_security_session */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_set_security_session
(
	vproc_mig_t j,
	uuid_t uuid,
	mach_port_t asport
);

/* Routine spawn2 */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_spawn2
(
	vproc_mig_t j,
	vm_offset_t job,
	mach_msg_type_number_t jobCnt,
	mach_port_t asport,
	pid_t *outpid,
	mach_port_t *obsrvport
);

/* Routine get_root_bootstrap */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_get_root_bootstrap
(
	vproc_mig_t j,
	mach_port_t *rootbs
);

/* Routine legacy_ipc_request */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_legacy_ipc_request
(
	vproc_mig_t j,
	vm_offset_t request,
	mach_msg_type_number_t requestCnt,
	mach_port_array_t request_fds,
	mach_msg_type_number_t request_fdsCnt,
	vm_offset_t *reply,
	mach_msg_type_number_t *replyCnt,
	mach_port_array_t *reply_fds,
	mach_msg_type_number_t *reply_fdsCnt,
	mach_port_t asport
);

/* Routine get_listener_port_rights */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_get_listener_port_rights
(
	vproc_mig_t j,
	mach_port_array_t *sports,
	mach_msg_type_number_t *sportsCnt
);

/* Routine register_gui_session */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t vproc_mig_register_gui_session
(
	vproc_mig_t j,
	mach_port_t asport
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

#ifndef __Request__job_subsystem__defined
#define __Request__job_subsystem__defined

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		cmd_t servercmd;
		uid_t serveruid;
		boolean_t ondemand;
	} __Request__create_server_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		uint64_t flags;
	} __Request__reboot2_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		name_t servicename;
		uint64_t flags;
	} __Request__check_in2_t __attribute__((unused));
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
		mach_msg_port_descriptor_t serviceport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		name_t servicename;
		uint64_t flags;
	} __Request__register2_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		name_t servicename;
		pid_t targetpid;
		uuid_t instanceid;
		uint64_t flags;
	} __Request__look_up2_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		name_t label;
		integer_t sig;
	} __Request__send_signal_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__parent_t __attribute__((unused));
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
		mach_msg_port_descriptor_t taskport;
		/* end of the kernel processed data */
	} __Request__post_fork_ping_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		uint64_t flags;
	} __Request__info_t __attribute__((unused));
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
		mach_msg_port_descriptor_t reqport;
		/* end of the kernel processed data */
	} __Request__subset_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__take_subset_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__getsocket_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		vproc_gsk_t inkey;
		vproc_gsk_t outkey;
		int64_t inval;
	} __Request__swap_integer_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		integer_t pri;
		integer_t err;
		mach_msg_type_number_t messageOffset; /* MiG doesn't use it */
		mach_msg_type_number_t messageCnt;
		char message[2048];
	} __Request__log_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		uid_t uid;
	} __Request__lookup_per_user_context_t __attribute__((unused));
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
		mach_msg_port_descriptor_t targetport;
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		name_t session;
		uint64_t flags;
	} __Request__move_subset_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t inval;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		vproc_gsk_t inkey;
		vproc_gsk_t outkey;
		mach_msg_type_number_t invalCnt;
	} __Request__swap_complex_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__log_drain_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t inval;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t invalCnt;
	} __Request__log_forward_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		name_t label;
		natural_t flags;
	} __Request__kickstart_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__lookup_children_t __attribute__((unused));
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
		mach_msg_port_descriptor_t reqport;
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		name_t session;
	} __Request__switch_to_session_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		pid_t pid;
	} __Request__pid_is_managed_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		name_t label;
	} __Request__port_for_label_t __attribute__((unused));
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
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		name_t session;
	} __Request__init_session_t __attribute__((unused));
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
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		uuid_t uuid;
	} __Request__set_security_session_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t job;
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t jobCnt;
	} __Request__spawn2_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__get_root_bootstrap_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t request;
		mach_msg_ool_ports_descriptor_t request_fds;
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t requestCnt;
		mach_msg_type_number_t request_fdsCnt;
	} __Request__legacy_ipc_request_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__get_listener_port_rights_t __attribute__((unused));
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
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
	} __Request__register_gui_session_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Request__job_subsystem__defined */

/* union of all requests */

#ifndef __RequestUnion__vproc_mig_job_subsystem__defined
#define __RequestUnion__vproc_mig_job_subsystem__defined
union __RequestUnion__vproc_mig_job_subsystem {
	__Request__create_server_t Request_vproc_mig_create_server;
	__Request__reboot2_t Request_vproc_mig_reboot2;
	__Request__check_in2_t Request_vproc_mig_check_in2;
	__Request__register2_t Request_vproc_mig_register2;
	__Request__look_up2_t Request_vproc_mig_look_up2;
	__Request__send_signal_t Request_vproc_mig_send_signal;
	__Request__parent_t Request_vproc_mig_parent;
	__Request__post_fork_ping_t Request_vproc_mig_post_fork_ping;
	__Request__info_t Request_vproc_mig_info;
	__Request__subset_t Request_vproc_mig_subset;
	__Request__take_subset_t Request_vproc_mig_take_subset;
	__Request__getsocket_t Request_vproc_mig_getsocket;
	__Request__swap_integer_t Request_vproc_mig_swap_integer;
	__Request__log_t Request_vproc_mig_log;
	__Request__lookup_per_user_context_t Request_vproc_mig_lookup_per_user_context;
	__Request__move_subset_t Request_vproc_mig_move_subset;
	__Request__swap_complex_t Request_vproc_mig_swap_complex;
	__Request__log_drain_t Request_vproc_mig_log_drain;
	__Request__log_forward_t Request_vproc_mig_log_forward;
	__Request__kickstart_t Request_vproc_mig_kickstart;
	__Request__lookup_children_t Request_vproc_mig_lookup_children;
	__Request__switch_to_session_t Request_vproc_mig_switch_to_session;
	__Request__pid_is_managed_t Request_vproc_mig_pid_is_managed;
	__Request__port_for_label_t Request_vproc_mig_port_for_label;
	__Request__init_session_t Request_vproc_mig_init_session;
	__Request__set_security_session_t Request_vproc_mig_set_security_session;
	__Request__spawn2_t Request_vproc_mig_spawn2;
	__Request__get_root_bootstrap_t Request_vproc_mig_get_root_bootstrap;
	__Request__legacy_ipc_request_t Request_vproc_mig_legacy_ipc_request;
	__Request__get_listener_port_rights_t Request_vproc_mig_get_listener_port_rights;
	__Request__register_gui_session_t Request_vproc_mig_register_gui_session;
};
#endif /* !__RequestUnion__vproc_mig_job_subsystem__defined */
/* typedefs for all replies */

#ifndef __Reply__job_subsystem__defined
#define __Reply__job_subsystem__defined

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		/* start of the kernel processed data */
		mach_msg_body_t msgh_body;
		mach_msg_port_descriptor_t serverport;
		/* end of the kernel processed data */
	} __Reply__create_server_t __attribute__((unused));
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
	} __Reply__reboot2_t __attribute__((unused));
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
		mach_msg_port_descriptor_t serviceport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		uuid_t instanceid;
	} __Reply__check_in2_t __attribute__((unused));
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
	} __Reply__register2_t __attribute__((unused));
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
		mach_msg_port_descriptor_t serviceport;
		/* end of the kernel processed data */
	} __Reply__look_up2_t __attribute__((unused));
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
	} __Reply__send_signal_t __attribute__((unused));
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
		mach_msg_port_descriptor_t parentport;
		/* end of the kernel processed data */
	} __Reply__parent_t __attribute__((unused));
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
		mach_msg_port_descriptor_t asport;
		/* end of the kernel processed data */
	} __Reply__post_fork_ping_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t names;
		mach_msg_ool_descriptor_t jobs;
		mach_msg_ool_descriptor_t actives;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t namesCnt;
		mach_msg_type_number_t jobsCnt;
		mach_msg_type_number_t activesCnt;
	} __Reply__info_t __attribute__((unused));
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
		mach_msg_port_descriptor_t subsetport;
		/* end of the kernel processed data */
	} __Reply__subset_t __attribute__((unused));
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
		mach_msg_port_descriptor_t reqport;
		mach_msg_port_descriptor_t recvport;
		mach_msg_ool_descriptor_t jobs;
		mach_msg_ool_ports_descriptor_t ports;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t jobsCnt;
		mach_msg_type_number_t portsCnt;
	} __Reply__take_subset_t __attribute__((unused));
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
		name_t sockpath;
	} __Reply__getsocket_t __attribute__((unused));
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
		int64_t outval;
	} __Reply__swap_integer_t __attribute__((unused));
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
	} __Reply__log_t __attribute__((unused));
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
		mach_msg_port_descriptor_t userbport;
		/* end of the kernel processed data */
	} __Reply__lookup_per_user_context_t __attribute__((unused));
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
	} __Reply__move_subset_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t outval;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t outvalCnt;
	} __Reply__swap_complex_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t outval;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t outvalCnt;
	} __Reply__log_drain_t __attribute__((unused));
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
	} __Reply__log_forward_t __attribute__((unused));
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
		pid_t pid;
	} __Reply__kickstart_t __attribute__((unused));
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
		mach_msg_ool_ports_descriptor_t childports;
		mach_msg_ool_descriptor_t childnames;
		mach_msg_ool_descriptor_t childprops;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t childportsCnt;
		mach_msg_type_number_t childnamesCnt;
		mach_msg_type_number_t childpropsCnt;
	} __Reply__lookup_children_t __attribute__((unused));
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
		mach_msg_port_descriptor_t newbsport;
		/* end of the kernel processed data */
	} __Reply__switch_to_session_t __attribute__((unused));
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
		boolean_t managed;
	} __Reply__pid_is_managed_t __attribute__((unused));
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
		mach_msg_port_descriptor_t jport;
		/* end of the kernel processed data */
	} __Reply__port_for_label_t __attribute__((unused));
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
	} __Reply__init_session_t __attribute__((unused));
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
	} __Reply__set_security_session_t __attribute__((unused));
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
		mach_msg_port_descriptor_t obsrvport;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		pid_t outpid;
	} __Reply__spawn2_t __attribute__((unused));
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
		mach_msg_port_descriptor_t rootbs;
		/* end of the kernel processed data */
	} __Reply__get_root_bootstrap_t __attribute__((unused));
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
		mach_msg_ool_ports_descriptor_t reply_fds;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t replyCnt;
		mach_msg_type_number_t reply_fdsCnt;
	} __Reply__legacy_ipc_request_t __attribute__((unused));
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
		mach_msg_ool_ports_descriptor_t sports;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t sportsCnt;
	} __Reply__get_listener_port_rights_t __attribute__((unused));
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
	} __Reply__register_gui_session_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Reply__job_subsystem__defined */

/* union of all replies */

#ifndef __ReplyUnion__vproc_mig_job_subsystem__defined
#define __ReplyUnion__vproc_mig_job_subsystem__defined
union __ReplyUnion__vproc_mig_job_subsystem {
	__Reply__create_server_t Reply_vproc_mig_create_server;
	__Reply__reboot2_t Reply_vproc_mig_reboot2;
	__Reply__check_in2_t Reply_vproc_mig_check_in2;
	__Reply__register2_t Reply_vproc_mig_register2;
	__Reply__look_up2_t Reply_vproc_mig_look_up2;
	__Reply__send_signal_t Reply_vproc_mig_send_signal;
	__Reply__parent_t Reply_vproc_mig_parent;
	__Reply__post_fork_ping_t Reply_vproc_mig_post_fork_ping;
	__Reply__info_t Reply_vproc_mig_info;
	__Reply__subset_t Reply_vproc_mig_subset;
	__Reply__take_subset_t Reply_vproc_mig_take_subset;
	__Reply__getsocket_t Reply_vproc_mig_getsocket;
	__Reply__swap_integer_t Reply_vproc_mig_swap_integer;
	__Reply__log_t Reply_vproc_mig_log;
	__Reply__lookup_per_user_context_t Reply_vproc_mig_lookup_per_user_context;
	__Reply__move_subset_t Reply_vproc_mig_move_subset;
	__Reply__swap_complex_t Reply_vproc_mig_swap_complex;
	__Reply__log_drain_t Reply_vproc_mig_log_drain;
	__Reply__log_forward_t Reply_vproc_mig_log_forward;
	__Reply__kickstart_t Reply_vproc_mig_kickstart;
	__Reply__lookup_children_t Reply_vproc_mig_lookup_children;
	__Reply__switch_to_session_t Reply_vproc_mig_switch_to_session;
	__Reply__pid_is_managed_t Reply_vproc_mig_pid_is_managed;
	__Reply__port_for_label_t Reply_vproc_mig_port_for_label;
	__Reply__init_session_t Reply_vproc_mig_init_session;
	__Reply__set_security_session_t Reply_vproc_mig_set_security_session;
	__Reply__spawn2_t Reply_vproc_mig_spawn2;
	__Reply__get_root_bootstrap_t Reply_vproc_mig_get_root_bootstrap;
	__Reply__legacy_ipc_request_t Reply_vproc_mig_legacy_ipc_request;
	__Reply__get_listener_port_rights_t Reply_vproc_mig_get_listener_port_rights;
	__Reply__register_gui_session_t Reply_vproc_mig_register_gui_session;
};
#endif /* !__RequestUnion__vproc_mig_job_subsystem__defined */

#ifndef subsystem_to_name_map_job
#define subsystem_to_name_map_job \
    { "create_server", 400 },\
    { "reboot2", 401 },\
    { "check_in2", 402 },\
    { "register2", 403 },\
    { "look_up2", 404 },\
    { "send_signal", 405 },\
    { "parent", 406 },\
    { "post_fork_ping", 407 },\
    { "info", 408 },\
    { "subset", 409 },\
    { "take_subset", 411 },\
    { "getsocket", 412 },\
    { "swap_integer", 416 },\
    { "log", 417 },\
    { "lookup_per_user_context", 418 },\
    { "move_subset", 419 },\
    { "swap_complex", 420 },\
    { "log_drain", 421 },\
    { "log_forward", 422 },\
    { "kickstart", 423 },\
    { "lookup_children", 425 },\
    { "switch_to_session", 426 },\
    { "pid_is_managed", 428 },\
    { "port_for_label", 429 },\
    { "init_session", 430 },\
    { "set_security_session", 431 },\
    { "spawn2", 435 },\
    { "get_root_bootstrap", 436 },\
    { "legacy_ipc_request", 437 },\
    { "get_listener_port_rights", 438 },\
    { "register_gui_session", 439 }
#endif

#ifdef __AfterMigUserHeader
__AfterMigUserHeader
#endif /* __AfterMigUserHeader */

#endif	 /* _job_user_ */
