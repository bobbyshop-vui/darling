#ifndef	_ocspd_server_
#define	_ocspd_server_

/* Module ocspd */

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

#ifndef	ocspd_MSG_COUNT
#define	ocspd_MSG_COUNT	10
#endif	/* ocspd_MSG_COUNT */

#include <mach/std_types.h>
#include <mach/mig.h>
#include <mach/mig.h>
#include <mach/mach_types.h>
#include <security_ocspd/ocspdTypes.h>
#include <stdint.h>

#ifdef __BeforeMigServerHeader
__BeforeMigServerHeader
#endif /* __BeforeMigServerHeader */

#ifndef MIG_SERVER_ROUTINE
#define MIG_SERVER_ROUTINE
#endif


/* Routine ocspdFetch */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_ocspdFetch
(
	mach_port_t serverport,
	audit_token_t sourceAudit,
	Data ocsp_req,
	mach_msg_type_number_t ocsp_reqCnt,
	Data *ocsp_rep,
	mach_msg_type_number_t *ocsp_repCnt
);

/* Routine ocspdCacheFlush */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_ocspdCacheFlush
(
	mach_port_t serverport,
	Data certID,
	mach_msg_type_number_t certIDCnt
);

/* Routine ocspdCacheFlushStale */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_ocspdCacheFlushStale
(
	mach_port_t serverport
);

/* Routine certFetch */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_certFetch
(
	mach_port_t serverport,
	audit_token_t sourceAudit,
	Data cert_url,
	mach_msg_type_number_t cert_urlCnt,
	Data *cert_data,
	mach_msg_type_number_t *cert_dataCnt
);

/* Routine crlFetch */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_crlFetch
(
	mach_port_t serverport,
	audit_token_t sourceAudit,
	Data crl_url,
	mach_msg_type_number_t crl_urlCnt,
	Data crl_issuer,
	mach_msg_type_number_t crl_issuerCnt,
	boolean_t cache_read,
	boolean_t cache_write,
	Data verify_time,
	mach_msg_type_number_t verify_timeCnt,
	Data *crl_data,
	mach_msg_type_number_t *crl_dataCnt
);

/* Routine crlRefresh */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_crlRefresh
(
	mach_port_t serverport,
	uint32_t stale_days,
	uint32_t expire_overlap_seconds,
	boolean_t purge_all,
	boolean_t full_crypto_verify
);

/* Routine crlFlush */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_crlFlush
(
	mach_port_t serverport,
	Data cert_url,
	mach_msg_type_number_t cert_urlCnt
);

/* Routine trustSettingsRead */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_trustSettingsRead
(
	mach_port_t serverport,
	audit_token_t sourceAudit,
	uint32_t domain,
	Data *trustSettings,
	mach_msg_type_number_t *trustSettingsCnt,
	OSStatus *rcode
);

/* Routine trustSettingsWrite */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_trustSettingsWrite
(
	mach_port_t serverport,
	audit_token_t sourceAudit,
	mach_port_t clientport,
	uint32_t domain,
	Data authBlob,
	mach_msg_type_number_t authBlobCnt,
	Data trustSettings,
	mach_msg_type_number_t trustSettingsCnt,
	OSStatus *rcode
);

/* Routine crlStatus */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
MIG_SERVER_ROUTINE
kern_return_t ocsp_server_crlStatus
(
	mach_port_t serverport,
	Data serial_number,
	mach_msg_type_number_t serial_numberCnt,
	Data cert_issuers,
	mach_msg_type_number_t cert_issuersCnt,
	Data crl_issuer,
	mach_msg_type_number_t crl_issuerCnt,
	Data crl_url,
	mach_msg_type_number_t crl_urlCnt
);

#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
boolean_t ocspd_server(
		mach_msg_header_t *InHeadP,
		mach_msg_header_t *OutHeadP);

#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
mig_routine_t ocspd_server_routine(
		mach_msg_header_t *InHeadP);


/* Description of this subsystem, for use in direct RPC */
extern const struct ocsp_server_ocspd_subsystem {
	mig_server_routine_t	server;	/* Server routine */
	mach_msg_id_t	start;	/* Min routine number */
	mach_msg_id_t	end;	/* Max routine number + 1 */
	unsigned int	maxsize;	/* Max msg size */
	vm_address_t	reserved;	/* Reserved */
	struct routine_descriptor	/*Array of routine descriptors */
		routine[10];
} ocsp_server_ocspd_subsystem;

/* typedefs for all requests */

#ifndef __Request__ocspd_subsystem__defined
#define __Request__ocspd_subsystem__defined

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		/* start of the kernel processed data */
		mach_msg_body_t msgh_body;
		mach_msg_ool_descriptor_t ocsp_req;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t ocsp_reqCnt;
	} __Request__ocspdFetch_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t certID;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t certIDCnt;
	} __Request__ocspdCacheFlush_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
	} __Request__ocspdCacheFlushStale_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t cert_url;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t cert_urlCnt;
	} __Request__certFetch_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t crl_url;
		mach_msg_ool_descriptor_t crl_issuer;
		mach_msg_ool_descriptor_t verify_time;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t crl_urlCnt;
		mach_msg_type_number_t crl_issuerCnt;
		boolean_t cache_read;
		boolean_t cache_write;
		mach_msg_type_number_t verify_timeCnt;
	} __Request__crlFetch_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		uint32_t stale_days;
		uint32_t expire_overlap_seconds;
		boolean_t purge_all;
		boolean_t full_crypto_verify;
	} __Request__crlRefresh_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t cert_url;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t cert_urlCnt;
	} __Request__crlFlush_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		NDR_record_t NDR;
		uint32_t domain;
	} __Request__trustSettingsRead_t __attribute__((unused));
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
		mach_msg_port_descriptor_t clientport;
		mach_msg_ool_descriptor_t authBlob;
		mach_msg_ool_descriptor_t trustSettings;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		uint32_t domain;
		mach_msg_type_number_t authBlobCnt;
		mach_msg_type_number_t trustSettingsCnt;
	} __Request__trustSettingsWrite_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t serial_number;
		mach_msg_ool_descriptor_t cert_issuers;
		mach_msg_ool_descriptor_t crl_issuer;
		mach_msg_ool_descriptor_t crl_url;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t serial_numberCnt;
		mach_msg_type_number_t cert_issuersCnt;
		mach_msg_type_number_t crl_issuerCnt;
		mach_msg_type_number_t crl_urlCnt;
	} __Request__crlStatus_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Request__ocspd_subsystem__defined */


/* union of all requests */

#ifndef __RequestUnion__ocsp_server_ocspd_subsystem__defined
#define __RequestUnion__ocsp_server_ocspd_subsystem__defined
union __RequestUnion__ocsp_server_ocspd_subsystem {
	__Request__ocspdFetch_t Request_ocspdFetch;
	__Request__ocspdCacheFlush_t Request_ocspdCacheFlush;
	__Request__ocspdCacheFlushStale_t Request_ocspdCacheFlushStale;
	__Request__certFetch_t Request_certFetch;
	__Request__crlFetch_t Request_crlFetch;
	__Request__crlRefresh_t Request_crlRefresh;
	__Request__crlFlush_t Request_crlFlush;
	__Request__trustSettingsRead_t Request_trustSettingsRead;
	__Request__trustSettingsWrite_t Request_trustSettingsWrite;
	__Request__crlStatus_t Request_crlStatus;
};
#endif /* __RequestUnion__ocsp_server_ocspd_subsystem__defined */
/* typedefs for all replies */

#ifndef __Reply__ocspd_subsystem__defined
#define __Reply__ocspd_subsystem__defined

#ifdef  __MigPackStructs
#pragma pack(push, 4)
#endif
	typedef struct {
		mach_msg_header_t Head;
		/* start of the kernel processed data */
		mach_msg_body_t msgh_body;
		mach_msg_ool_descriptor_t ocsp_rep;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t ocsp_repCnt;
	} __Reply__ocspdFetch_t __attribute__((unused));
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
	} __Reply__ocspdCacheFlush_t __attribute__((unused));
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
	} __Reply__ocspdCacheFlushStale_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t cert_data;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t cert_dataCnt;
	} __Reply__certFetch_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t crl_data;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t crl_dataCnt;
	} __Reply__crlFetch_t __attribute__((unused));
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
	} __Reply__crlRefresh_t __attribute__((unused));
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
	} __Reply__crlFlush_t __attribute__((unused));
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
		mach_msg_ool_descriptor_t trustSettings;
		/* end of the kernel processed data */
		NDR_record_t NDR;
		mach_msg_type_number_t trustSettingsCnt;
		OSStatus rcode;
	} __Reply__trustSettingsRead_t __attribute__((unused));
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
		OSStatus rcode;
	} __Reply__trustSettingsWrite_t __attribute__((unused));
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
	} __Reply__crlStatus_t __attribute__((unused));
#ifdef  __MigPackStructs
#pragma pack(pop)
#endif
#endif /* !__Reply__ocspd_subsystem__defined */


/* union of all replies */

#ifndef __ReplyUnion__ocsp_server_ocspd_subsystem__defined
#define __ReplyUnion__ocsp_server_ocspd_subsystem__defined
union __ReplyUnion__ocsp_server_ocspd_subsystem {
	__Reply__ocspdFetch_t Reply_ocspdFetch;
	__Reply__ocspdCacheFlush_t Reply_ocspdCacheFlush;
	__Reply__ocspdCacheFlushStale_t Reply_ocspdCacheFlushStale;
	__Reply__certFetch_t Reply_certFetch;
	__Reply__crlFetch_t Reply_crlFetch;
	__Reply__crlRefresh_t Reply_crlRefresh;
	__Reply__crlFlush_t Reply_crlFlush;
	__Reply__trustSettingsRead_t Reply_trustSettingsRead;
	__Reply__trustSettingsWrite_t Reply_trustSettingsWrite;
	__Reply__crlStatus_t Reply_crlStatus;
};
#endif /* __ReplyUnion__ocsp_server_ocspd_subsystem__defined */

#ifndef subsystem_to_name_map_ocspd
#define subsystem_to_name_map_ocspd \
    { "ocspdFetch", 33003 },\
    { "ocspdCacheFlush", 33004 },\
    { "ocspdCacheFlushStale", 33005 },\
    { "certFetch", 33006 },\
    { "crlFetch", 33007 },\
    { "crlRefresh", 33008 },\
    { "crlFlush", 33009 },\
    { "trustSettingsRead", 33010 },\
    { "trustSettingsWrite", 33011 },\
    { "crlStatus", 33012 }
#endif

#ifdef __AfterMigServerHeader
__AfterMigServerHeader
#endif /* __AfterMigServerHeader */

#endif	 /* _ocspd_server_ */
