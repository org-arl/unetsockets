/* This is an automatically generated file. Do not edit. */

#ifndef UNETSOCKET_MESSAGES_H
#define UNETSOCKET_MESSAGES_H

#include <fjage.h>
#include <math.h>

#ifndef __cplusplus

typedef enum { unet_LinkActivity_UNSET, unet_LinkActivity_TX, unet_LinkActivity_RX } unet_LinkActivity;
static const char *const unet_LinkActivity_names[] = { NULL, "TX", "RX" };

typedef enum { unet_Priority_URGENT, unet_Priority_HIGH, unet_Priority_NORMAL, unet_Priority_LOW, unet_Priority_IDLE } unet_Priority;
static const char *const unet_Priority_names[] = { "URGENT", "HIGH", "NORMAL", "LOW", "IDLE" };

typedef enum { unet_ReservationStatus_UNSET, unet_ReservationStatus_START, unet_ReservationStatus_END, unet_ReservationStatus_FAILURE, unet_ReservationStatus_CANCEL, unet_ReservationStatus_REQUEST } unet_ReservationStatus;
static const char *const unet_ReservationStatus_names[] = { NULL, "START", "END", "FAILURE", "CANCEL", "REQUEST" };

typedef enum { unet_Robustness_ROBUST, unet_Robustness_NORMAL } unet_Robustness;
static const char *const unet_Robustness_names[] = { "ROBUST", "NORMAL" };

typedef enum { unet_RouteInfoOperation_UNSET, unet_RouteInfoOperation_CREATE, unet_RouteInfoOperation_CHANGE, unet_RouteInfoOperation_DELETE } unet_RouteInfoOperation;
static const char *const unet_RouteInfoOperation_names[] = { NULL, "CREATE", "CHANGE", "DELETE" };

#define unet_AgentLifecycleNtf_FIELDS(F) \
  F(String, agentClassName, NULL) \
  F(String, containerName, NULL)
FJAGE_MESSAGE(unet_AgentLifecycleNtf, "org.arl.unet.AgentLifecycleNtf", fjage_Performative_INFORM);
#define unet_new_AgentLifecycleNtf(...) FJAGE_NEW_(unet_AgentLifecycleNtf, __VA_ARGS__)

/* exception is not in the struct: it is read by name from fjage_Message_fields(). */
#define unet_AbnormalTerminationNtf_FIELDS(F) \
  F(String, agentClassName, NULL) \
  F(String, containerName, NULL)
FJAGE_CHILD_MESSAGE(unet_AbnormalTerminationNtf, unet_AgentLifecycleNtf, "org.arl.unet.AbnormalTerminationNtf", fjage_Performative_INFORM);
#define unet_new_AbnormalTerminationNtf(...) FJAGE_NEW_(unet_AbnormalTerminationNtf, __VA_ARGS__)

#define unet_AgentStartNtf_FIELDS(F) \
  F(String, agentClassName, NULL) \
  F(String, containerName, NULL) \
  F(array(String), services, NULL)
FJAGE_CHILD_MESSAGE(unet_AgentStartNtf, unet_AgentLifecycleNtf, "org.arl.unet.AgentStartNtf", fjage_Performative_INFORM);
#define unet_new_AgentStartNtf(...) FJAGE_NEW_(unet_AgentStartNtf, __VA_ARGS__)

#define unet_AgentTerminationNtf_FIELDS(F) \
  F(String, agentClassName, NULL) \
  F(String, containerName, NULL)
FJAGE_CHILD_MESSAGE(unet_AgentTerminationNtf, unet_AgentLifecycleNtf, "org.arl.unet.AgentTerminationNtf", fjage_Performative_INFORM);
#define unet_new_AgentTerminationNtf(...) FJAGE_NEW_(unet_AgentTerminationNtf, __VA_ARGS__)

#define unet_CancelReq_FIELDS(F) \
  F(String, id, NULL)
FJAGE_MESSAGE(unet_CancelReq, "org.arl.unet.CancelReq", fjage_Performative_REQUEST);
#define unet_new_CancelReq(...) FJAGE_NEW_(unet_CancelReq, __VA_ARGS__)

#define unet_CapabilityListRsp_FIELDS(F) \
  F(array(String), capSet, NULL)
FJAGE_MESSAGE(unet_CapabilityListRsp, "org.arl.unet.CapabilityListRsp", fjage_Performative_INFORM);
#define unet_new_CapabilityListRsp(...) FJAGE_NEW_(unet_CapabilityListRsp, __VA_ARGS__)

#define unet_CapabilityReq_FIELDS(F) \
  F(String, cap, NULL)
FJAGE_MESSAGE(unet_CapabilityReq, "org.arl.unet.CapabilityReq", fjage_Performative_QUERY_IF);
#define unet_new_CapabilityReq(...) FJAGE_NEW_(unet_CapabilityReq, __VA_ARGS__)

#define unet_ClearReq_FIELDS(F)
FJAGE_MESSAGE(unet_ClearReq, "org.arl.unet.ClearReq", fjage_Performative_REQUEST);
#define unet_new_ClearReq(...) FJAGE_NEW_(unet_ClearReq, __VA_ARGS__)

#define unet_DatagramDeliveryNtf_FIELDS(F)
FJAGE_MESSAGE(unet_DatagramDeliveryNtf, "org.arl.unet.DatagramDeliveryNtf", fjage_Performative_INFORM);
#define unet_new_DatagramDeliveryNtf(...) FJAGE_NEW_(unet_DatagramDeliveryNtf, __VA_ARGS__)

#define unet_RemoteSuccessNtf_FIELDS(F)
FJAGE_CHILD_MESSAGE(unet_RemoteSuccessNtf, unet_DatagramDeliveryNtf, "org.arl.unet.remote.RemoteSuccessNtf", fjage_Performative_INFORM);
#define unet_new_RemoteSuccessNtf(...) FJAGE_NEW_(unet_RemoteSuccessNtf, __VA_ARGS__)

#define unet_DatagramFailureNtf_FIELDS(F)
FJAGE_MESSAGE(unet_DatagramFailureNtf, "org.arl.unet.DatagramFailureNtf", fjage_Performative_INFORM);
#define unet_new_DatagramFailureNtf(...) FJAGE_NEW_(unet_DatagramFailureNtf, __VA_ARGS__)

#define unet_RemoteFailureNtf_FIELDS(F) \
  F(String, reason, NULL)
FJAGE_CHILD_MESSAGE(unet_RemoteFailureNtf, unet_DatagramFailureNtf, "org.arl.unet.remote.RemoteFailureNtf", fjage_Performative_INFORM);
#define unet_new_RemoteFailureNtf(...) FJAGE_NEW_(unet_RemoteFailureNtf, __VA_ARGS__)

#define unet_DatagramNtf_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(int32_t, protocol, 0) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL)
FJAGE_MESSAGE(unet_DatagramNtf, "org.arl.unet.DatagramNtf", fjage_Performative_INFORM);
#define unet_new_DatagramNtf(...) FJAGE_NEW_(unet_DatagramNtf, __VA_ARGS__)

#define unet_RxFrameNtf_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(int32_t, protocol, 0) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(int32_t, type, 1) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(array(double), location, NULL) \
  F(int32_t, bits, 0) \
  F(MaybeInt, errors, UnsetInt()) \
  F(float, rssi, NAN) \
  F(float, cfo, NAN) \
  F(array(float), metrics, NULL) \
  F(String, schemeCode, NULL) \
  F(array(uint8_t), bytes, NULL)
FJAGE_CHILD_MESSAGE(unet_RxFrameNtf, unet_DatagramNtf, "org.arl.unet.phy.RxFrameNtf", fjage_Performative_INFORM);
#define unet_new_RxFrameNtf(...) FJAGE_NEW_(unet_RxFrameNtf, __VA_ARGS__)

#define unet_RxJanusFrameNtf_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(int32_t, protocol, 0) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(int32_t, type, 3) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(array(double), location, NULL) \
  F(int32_t, bits, 0) \
  F(MaybeInt, errors, UnsetInt()) \
  F(float, rssi, NAN) \
  F(float, cfo, NAN) \
  F(array(float), metrics, NULL) \
  F(String, schemeCode, NULL) \
  F(array(uint8_t), bytes, NULL) \
  F(int32_t, classUserID, 0) \
  F(int32_t, appType, 0) \
  F(int64_t, appData, 0) \
  F(bool, mobility, false) \
  F(bool, canForward, false) \
  F(bool, txRxFlag, false) \
  F(float, reservationDuration, 0.0f) \
  F(float, repeatInterval, 0.0f)
FJAGE_CHILD_MESSAGE(unet_RxJanusFrameNtf, unet_RxFrameNtf, "org.arl.unet.phy.RxJanusFrameNtf", fjage_Performative_INFORM);
#define unet_new_RxJanusFrameNtf(...) FJAGE_NEW_(unet_RxJanusFrameNtf, __VA_ARGS__)

#define unet_RxSWiG1FrameNtf_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(int32_t, protocol, 0) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(int32_t, type, 3) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(array(double), location, NULL) \
  F(int32_t, bits, 0) \
  F(MaybeInt, errors, UnsetInt()) \
  F(float, rssi, NAN) \
  F(float, cfo, NAN) \
  F(array(float), metrics, NULL) \
  F(String, schemeCode, NULL) \
  F(array(uint8_t), bytes, NULL) \
  F(int64_t, appData, 0)
FJAGE_CHILD_MESSAGE(unet_RxSWiG1FrameNtf, unet_RxFrameNtf, "org.arl.unet.phy.RxSWiG1FrameNtf", fjage_Performative_INFORM);
#define unet_new_RxSWiG1FrameNtf(...) FJAGE_NEW_(unet_RxSWiG1FrameNtf, __VA_ARGS__)

#define unet_RemoteMessageNtf_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(int32_t, protocol, 0) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(String, mimeType, "application/octet-stream")
FJAGE_CHILD_MESSAGE(unet_RemoteMessageNtf, unet_DatagramNtf, "org.arl.unet.remote.RemoteMessageNtf", fjage_Performative_INFORM);
#define unet_new_RemoteMessageNtf(...) FJAGE_NEW_(unet_RemoteMessageNtf, __VA_ARGS__)

#define unet_RemoteTextNtf_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(int32_t, protocol, 0) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(String, mimeType, "application/x-chat") \
  F(String, text, NULL)
FJAGE_CHILD_MESSAGE(unet_RemoteTextNtf, unet_RemoteMessageNtf, "org.arl.unet.remote.RemoteTextNtf", fjage_Performative_INFORM);
#define unet_new_RemoteTextNtf(...) FJAGE_NEW_(unet_RemoteTextNtf, __VA_ARGS__)

#define unet_DatagramReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false)
FJAGE_MESSAGE(unet_DatagramReq, "org.arl.unet.DatagramReq", fjage_Performative_REQUEST);
#define unet_new_DatagramReq(...) FJAGE_NEW_(unet_DatagramReq, __VA_ARGS__)

#define unet_DatagramTraceReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false)
FJAGE_CHILD_MESSAGE(unet_DatagramTraceReq, unet_DatagramReq, "org.arl.unet.net.DatagramTraceReq", fjage_Performative_REQUEST);
#define unet_new_DatagramTraceReq(...) FJAGE_NEW_(unet_DatagramTraceReq, __VA_ARGS__)

#define unet_TxFrameReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false) \
  F(int32_t, type, 1) \
  F(bool, timestamped, false) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(bool, wakeup, false)
FJAGE_CHILD_MESSAGE(unet_TxFrameReq, unet_DatagramReq, "org.arl.unet.phy.TxFrameReq", fjage_Performative_REQUEST);
#define unet_new_TxFrameReq(...) FJAGE_NEW_(unet_TxFrameReq, __VA_ARGS__)

#define unet_TxJanusFrameReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false) \
  F(int32_t, type, 3) \
  F(bool, timestamped, false) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(bool, wakeup, false) \
  F(int32_t, classUserID, 42) \
  F(int32_t, appType, 0) \
  F(int64_t, appData, 0) \
  F(MaybeBool, mobility, UnsetBool()) \
  F(MaybeBool, canForward, UnsetBool()) \
  F(bool, txRxFlag, true) \
  F(float, reservationDuration, 0.0f) \
  F(float, repeatInterval, 0.0f)
FJAGE_CHILD_MESSAGE(unet_TxJanusFrameReq, unet_TxFrameReq, "org.arl.unet.phy.TxJanusFrameReq", fjage_Performative_REQUEST);
#define unet_new_TxJanusFrameReq(...) FJAGE_NEW_(unet_TxJanusFrameReq, __VA_ARGS__)

#define unet_TxSWiG1FrameReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false) \
  F(int32_t, type, 3) \
  F(bool, timestamped, false) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(bool, wakeup, false) \
  F(int64_t, appData, 0)
FJAGE_CHILD_MESSAGE(unet_TxSWiG1FrameReq, unet_TxFrameReq, "org.arl.unet.phy.TxSWiG1FrameReq", fjage_Performative_REQUEST);
#define unet_new_TxSWiG1FrameReq(...) FJAGE_NEW_(unet_TxSWiG1FrameReq, __VA_ARGS__)

#define unet_RemoteMessageReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false) \
  F(String, mimeType, "application/octet-stream") \
  F(String, remoteRecipient, NULL) \
  F(String, mailbox, NULL) \
  F(String, messageClass, NULL)
FJAGE_CHILD_MESSAGE(unet_RemoteMessageReq, unet_DatagramReq, "org.arl.unet.remote.RemoteMessageReq", fjage_Performative_REQUEST);
#define unet_new_RemoteMessageReq(...) FJAGE_NEW_(unet_RemoteMessageReq, __VA_ARGS__)

#define unet_RemoteExecReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false) \
  F(String, mimeType, "application/x-command") \
  F(String, remoteRecipient, NULL) \
  F(String, mailbox, NULL) \
  F(String, messageClass, NULL) \
  F(String, command, NULL) \
  F(String, credentials, NULL)
FJAGE_CHILD_MESSAGE(unet_RemoteExecReq, unet_RemoteMessageReq, "org.arl.unet.remote.RemoteExecReq", fjage_Performative_REQUEST);
#define unet_new_RemoteExecReq(...) FJAGE_NEW_(unet_RemoteExecReq, __VA_ARGS__)

#define unet_RemoteTextReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(enum(unet_Robustness), robustness, unet_Robustness_NORMAL) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(bool, shortcircuit, true) \
  F(String, route, NULL) \
  F(bool, progress, false) \
  F(String, mimeType, "application/x-chat") \
  F(String, remoteRecipient, NULL) \
  F(String, mailbox, NULL) \
  F(String, messageClass, NULL) \
  F(String, text, NULL)
FJAGE_CHILD_MESSAGE(unet_RemoteTextReq, unet_RemoteMessageReq, "org.arl.unet.remote.RemoteTextReq", fjage_Performative_REQUEST);
#define unet_new_RemoteTextReq(...) FJAGE_NEW_(unet_RemoteTextReq, __VA_ARGS__)

#define unet_DatagramTransmissionNtf_FIELDS(F) \
  F(int32_t, to, -1)
FJAGE_MESSAGE(unet_DatagramTransmissionNtf, "org.arl.unet.DatagramTransmissionNtf", fjage_Performative_INFORM);
#define unet_new_DatagramTransmissionNtf(...) FJAGE_NEW_(unet_DatagramTransmissionNtf, __VA_ARGS__)

#define unet_TxFrameNtf_FIELDS(F) \
  F(int32_t, to, -1) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(int32_t, type, -1) \
  F(array(double), location, NULL)
FJAGE_CHILD_MESSAGE(unet_TxFrameNtf, unet_DatagramTransmissionNtf, "org.arl.unet.phy.TxFrameNtf", fjage_Performative_INFORM);
#define unet_new_TxFrameNtf(...) FJAGE_NEW_(unet_TxFrameNtf, __VA_ARGS__)

#define unet_FailureNtf_FIELDS(F) \
  F(String, reason, NULL)
FJAGE_MESSAGE(unet_FailureNtf, "org.arl.unet.FailureNtf", fjage_Performative_FAILURE);
#define unet_new_FailureNtf(...) FJAGE_NEW_(unet_FailureNtf, __VA_ARGS__)

/* paramValues is not in the struct: it is read by name from fjage_Message_fields(). */
#define unet_ParamChangeNtf_FIELDS(F) \
  F(array(String), readonly, NULL) \
  F(int32_t, index, -1)
FJAGE_MESSAGE(unet_ParamChangeNtf, "org.arl.unet.ParamChangeNtf", fjage_Performative_INFORM);
#define unet_new_ParamChangeNtf(...) FJAGE_NEW_(unet_ParamChangeNtf, __VA_ARGS__)

#define unet_ProgressNtf_FIELDS(F) \
  F(int32_t, peer, 0) \
  F(int64_t, transferred, 0) \
  F(int64_t, total, 0) \
  F(bool, incoming, false) \
  F(String, filename, NULL)
FJAGE_MESSAGE(unet_ProgressNtf, "org.arl.unet.ProgressNtf", fjage_Performative_INFORM);
#define unet_new_ProgressNtf(...) FJAGE_NEW_(unet_ProgressNtf, __VA_ARGS__)

#define unet_RefuseRsp_FIELDS(F) \
  F(String, reason, NULL)
FJAGE_MESSAGE(unet_RefuseRsp, "org.arl.unet.RefuseRsp", fjage_Performative_REFUSE);
#define unet_new_RefuseRsp(...) FJAGE_NEW_(unet_RefuseRsp, __VA_ARGS__)

/* details is not in the struct: it is read by name from fjage_Message_fields(). */
#define unet_SystemNtf_FIELDS(F) \
  F(String, level, "WARNING") \
  F(String, description, NULL)
FJAGE_MESSAGE(unet_SystemNtf, "org.arl.unet.SystemNtf", fjage_Performative_INFORM);
#define unet_new_SystemNtf(...) FJAGE_NEW_(unet_SystemNtf, __VA_ARGS__)

#define unet_TestReportNtf_FIELDS(F) \
  F(array(String), report, NULL) \
  F(bool, pass, true)
FJAGE_MESSAGE(unet_TestReportNtf, "org.arl.unet.TestReportNtf", fjage_Performative_INFORM);
#define unet_new_TestReportNtf(...) FJAGE_NEW_(unet_TestReportNtf, __VA_ARGS__)

#define unet_AddressAllocReq_FIELDS(F) \
  F(String, name, NULL) \
  F(MaybeInt, addressSize, UnsetInt())
FJAGE_MESSAGE(unet_AddressAllocReq, "org.arl.unet.addr.AddressAllocReq", fjage_Performative_REQUEST);
#define unet_new_AddressAllocReq(...) FJAGE_NEW_(unet_AddressAllocReq, __VA_ARGS__)

#define unet_AddressAllocRsp_FIELDS(F) \
  F(int32_t, address, -1)
FJAGE_MESSAGE(unet_AddressAllocRsp, "org.arl.unet.addr.AddressAllocRsp", fjage_Performative_INFORM);
#define unet_new_AddressAllocRsp(...) FJAGE_NEW_(unet_AddressAllocRsp, __VA_ARGS__)

#define unet_AddressResolutionReq_FIELDS(F) \
  F(String, name, NULL)
FJAGE_MESSAGE(unet_AddressResolutionReq, "org.arl.unet.addr.AddressResolutionReq", fjage_Performative_REQUEST);
#define unet_new_AddressResolutionReq(...) FJAGE_NEW_(unet_AddressResolutionReq, __VA_ARGS__)

#define unet_AddressResolutionRsp_FIELDS(F) \
  F(int32_t, address, -1) \
  F(String, name, NULL)
FJAGE_MESSAGE(unet_AddressResolutionRsp, "org.arl.unet.addr.AddressResolutionRsp", fjage_Performative_INFORM);
#define unet_new_AddressResolutionRsp(...) FJAGE_NEW_(unet_AddressResolutionRsp, __VA_ARGS__)

#define unet_BasebandSignal_FIELDS(F) \
  F(array(float), signal, NULL) \
  F(float, fc, -1.0f) \
  F(float, fs, -1.0f) \
  F(int32_t, channels, 1) \
  F(int32_t, preamble, 0)
FJAGE_MESSAGE(unet_BasebandSignal, "org.arl.unet.bb.BasebandSignal", fjage_Performative_INFORM);
#define unet_new_BasebandSignal(...) FJAGE_NEW_(unet_BasebandSignal, __VA_ARGS__)

#define unet_RxBasebandSignalNtf_FIELDS(F) \
  F(array(float), signal, NULL) \
  F(float, fc, -1.0f) \
  F(float, fs, -1.0f) \
  F(int32_t, channels, 1) \
  F(int32_t, preamble, 0) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(array(double), location, NULL) \
  F(float, rssi, NAN) \
  F(int32_t, preambleLength, 0)
FJAGE_CHILD_MESSAGE(unet_RxBasebandSignalNtf, unet_BasebandSignal, "org.arl.unet.bb.RxBasebandSignalNtf", fjage_Performative_INFORM);
#define unet_new_RxBasebandSignalNtf(...) FJAGE_NEW_(unet_RxBasebandSignalNtf, __VA_ARGS__)

#define unet_TxBasebandSignalReq_FIELDS(F) \
  F(array(float), signal, NULL) \
  F(float, fc, -1.0f) \
  F(float, fs, -1.0f) \
  F(int32_t, channels, 1) \
  F(int32_t, preamble, 0) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(bool, wakeup, false) \
  F(float, powerLevel, NAN)
FJAGE_CHILD_MESSAGE(unet_TxBasebandSignalReq, unet_BasebandSignal, "org.arl.unet.bb.TxBasebandSignalReq", fjage_Performative_REQUEST);
#define unet_new_TxBasebandSignalReq(...) FJAGE_NEW_(unet_TxBasebandSignalReq, __VA_ARGS__)

#define unet_SignalToFrameReq_FIELDS(F) \
  F(array(float), signal, NULL) \
  F(float, fc, -1.0f) \
  F(float, fs, -1.0f) \
  F(int32_t, channels, 1) \
  F(int32_t, preamble, 0) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(array(double), location, NULL) \
  F(float, rssi, NAN) \
  F(int32_t, preambleLength, 0)
FJAGE_CHILD_MESSAGE(unet_SignalToFrameReq, unet_BasebandSignal, "org.arl.unet.phy.SignalToFrameReq", fjage_Performative_REQUEST);
#define unet_new_SignalToFrameReq(...) FJAGE_NEW_(unet_SignalToFrameReq, __VA_ARGS__)

#define unet_DetectionNtf_FIELDS(F) \
  F(MaybeLong, captureStartTime, UnsetLong()) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(MaybeInt, rxDuration, UnsetInt()) \
  F(int32_t, preamble, -1) \
  F(float, detector, 0.0f)
FJAGE_MESSAGE(unet_DetectionNtf, "org.arl.unet.bb.DetectionNtf", fjage_Performative_INFORM);
#define unet_new_DetectionNtf(...) FJAGE_NEW_(unet_DetectionNtf, __VA_ARGS__)

#define unet_GetPreambleSignalReq_FIELDS(F) \
  F(int32_t, preamble, -1)
FJAGE_MESSAGE(unet_GetPreambleSignalReq, "org.arl.unet.bb.GetPreambleSignalReq", fjage_Performative_REQUEST);
#define unet_new_GetPreambleSignalReq(...) FJAGE_NEW_(unet_GetPreambleSignalReq, __VA_ARGS__)

#define unet_RecordBasebandSignalReq_FIELDS(F) \
  F(MaybeLong, recStartTime, UnsetLong()) \
  F(MaybeInt, recLength, UnsetInt())
FJAGE_MESSAGE(unet_RecordBasebandSignalReq, "org.arl.unet.bb.RecordBasebandSignalReq", fjage_Performative_REQUEST);
#define unet_new_RecordBasebandSignalReq(...) FJAGE_NEW_(unet_RecordBasebandSignalReq, __VA_ARGS__)

#define unet_TxEndNtf_FIELDS(F) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(int32_t, preamble, -1) \
  F(array(double), location, NULL)
FJAGE_MESSAGE(unet_TxEndNtf, "org.arl.unet.bb.TxEndNtf", fjage_Performative_INFORM);
#define unet_new_TxEndNtf(...) FJAGE_NEW_(unet_TxEndNtf, __VA_ARGS__)

#define unet_TxStartNtf_FIELDS(F) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(MaybeInt, txDuration, UnsetInt()) \
  F(int32_t, preamble, -1)
FJAGE_MESSAGE(unet_TxStartNtf, "org.arl.unet.bb.TxStartNtf", fjage_Performative_INFORM);
#define unet_new_TxStartNtf(...) FJAGE_NEW_(unet_TxStartNtf, __VA_ARGS__)

#define unet_PMMSleepReq_FIELDS(F) \
  F(bool, wakeOnAcoustic, false) \
  F(bool, wakeOnGPIO, false)
FJAGE_MESSAGE(unet_PMMSleepReq, "org.arl.unet.device.PMMSleepReq", fjage_Performative_REQUEST);
#define unet_new_PMMSleepReq(...) FJAGE_NEW_(unet_PMMSleepReq, __VA_ARGS__)

#define unet_LinkActivityNtf_FIELDS(F) \
  F(int32_t, peer, -1) \
  F(enum(unet_LinkActivity), activity, unet_LinkActivity_UNSET) \
  F(float, duration, 0.0f)
FJAGE_MESSAGE(unet_LinkActivityNtf, "org.arl.unet.link.LinkActivityNtf", fjage_Performative_INFORM);
#define unet_new_LinkActivityNtf(...) FJAGE_NEW_(unet_LinkActivityNtf, __VA_ARGS__)

#define unet_LinkPerformanceNtf_FIELDS(F) \
  F(int32_t, to, 0) \
  F(String, schemeCode, NULL) \
  F(MaybeInt, powerLevel, UnsetInt()) \
  F(int32_t, bits, 0) \
  F(array(int32_t), errors, NULL) \
  F(array(float), rssi, NULL)
FJAGE_MESSAGE(unet_LinkPerformanceNtf, "org.arl.unet.link.LinkPerformanceNtf", fjage_Performative_INFORM);
#define unet_new_LinkPerformanceNtf(...) FJAGE_NEW_(unet_LinkPerformanceNtf, __VA_ARGS__)

#define unet_LinkSchemeNtf_FIELDS(F) \
  F(int32_t, to, 0) \
  F(String, schemeCode, NULL) \
  F(MaybeInt, powerLevel, UnsetInt()) \
  F(int32_t, type, 2)
FJAGE_MESSAGE(unet_LinkSchemeNtf, "org.arl.unet.link.LinkSchemeNtf", fjage_Performative_INFORM);
#define unet_new_LinkSchemeNtf(...) FJAGE_NEW_(unet_LinkSchemeNtf, __VA_ARGS__)

#define unet_LinkSchemeReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(String, schemeCode, NULL) \
  F(MaybeInt, powerLevel, UnsetInt()) \
  F(int32_t, test, 0) \
  F(bool, rxOnly, false)
FJAGE_MESSAGE(unet_LinkSchemeReq, "org.arl.unet.link.LinkSchemeReq", fjage_Performative_REQUEST);
#define unet_new_LinkSchemeReq(...) FJAGE_NEW_(unet_LinkSchemeReq, __VA_ARGS__)

#define unet_LinkStatusNtf_FIELDS(F) \
  F(int32_t, to, 0) \
  F(MaybeBool, up, UnsetBool()) \
  F(float, quality, NAN)
FJAGE_MESSAGE(unet_LinkStatusNtf, "org.arl.unet.link.LinkStatusNtf", fjage_Performative_INFORM);
#define unet_new_LinkStatusNtf(...) FJAGE_NEW_(unet_LinkStatusNtf, __VA_ARGS__)

#define unet_LinkTuneReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(bool, inbound, false) \
  F(int32_t, candidates, 3) \
  F(int32_t, frames, 0)
FJAGE_MESSAGE(unet_LinkTuneReq, "org.arl.unet.link.LinkTuneReq", fjage_Performative_REQUEST);
#define unet_new_LinkTuneReq(...) FJAGE_NEW_(unet_LinkTuneReq, __VA_ARGS__)

#define unet_PredictPerformanceNtf_FIELDS(F) \
  F(int32_t, to, 0) \
  F(String, schemeCode, NULL) \
  F(double, ber, NAN) \
  F(double, berSigma, NAN) \
  F(bool, valid, false) \
  F(double, age, NAN) \
  F(String, fec, NULL) \
  F(bool, fecOk, false)
FJAGE_MESSAGE(unet_PredictPerformanceNtf, "org.arl.unet.link.PredictPerformanceNtf", fjage_Performative_INFORM);
#define unet_new_PredictPerformanceNtf(...) FJAGE_NEW_(unet_PredictPerformanceNtf, __VA_ARGS__)

#define unet_PredictPerformanceReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(String, schemeCode, NULL)
FJAGE_MESSAGE(unet_PredictPerformanceReq, "org.arl.unet.link.PredictPerformanceReq", fjage_Performative_REQUEST);
#define unet_new_PredictPerformanceReq(...) FJAGE_NEW_(unet_PredictPerformanceReq, __VA_ARGS__)

#define unet_ProbeReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(int32_t, delay, 0) \
  F(MaybeInt, powerLevel, UnsetInt())
FJAGE_MESSAGE(unet_ProbeReq, "org.arl.unet.link.ProbeReq", fjage_Performative_REQUEST);
#define unet_new_ProbeReq(...) FJAGE_NEW_(unet_ProbeReq, __VA_ARGS__)

#define unet_BeaconReq_FIELDS(F) \
  F(int32_t, type, 0) \
  F(int32_t, to, 0) \
  F(bool, txLocation, false) \
  F(array(uint8_t), data, NULL)
FJAGE_MESSAGE(unet_BeaconReq, "org.arl.unet.localization.BeaconReq", fjage_Performative_REQUEST);
#define unet_new_BeaconReq(...) FJAGE_NEW_(unet_BeaconReq, __VA_ARGS__)

#define unet_BearingNtf_FIELDS(F) \
  F(double, azimuth, NAN) \
  F(double, elevation, NAN) \
  F(double, worldAzimuth, NAN) \
  F(double, worldElevation, NAN) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(double, pitch, NAN) \
  F(double, roll, NAN) \
  F(double, yaw, NAN) \
  F(array(double), location, NULL)
FJAGE_MESSAGE(unet_BearingNtf, "org.arl.unet.localization.BearingNtf", fjage_Performative_INFORM);
#define unet_new_BearingNtf(...) FJAGE_NEW_(unet_BearingNtf, __VA_ARGS__)

#define unet_InterrogationNtf_FIELDS(F) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(int32_t, type, 0) \
  F(int64_t, rxStartTime, 0) \
  F(array(uint8_t), data, NULL) \
  F(bool, responded, false)
FJAGE_MESSAGE(unet_InterrogationNtf, "org.arl.unet.localization.InterrogationNtf", fjage_Performative_INFORM);
#define unet_new_InterrogationNtf(...) FJAGE_NEW_(unet_InterrogationNtf, __VA_ARGS__)

#define unet_PeerLocationNtf_FIELDS(F) \
  F(int32_t, peer, -1) \
  F(list(double), peerLocation, NULL) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(list(double), location, NULL)
FJAGE_MESSAGE(unet_PeerLocationNtf, "org.arl.unet.localization.PeerLocationNtf", fjage_Performative_INFORM);
#define unet_new_PeerLocationNtf(...) FJAGE_NEW_(unet_PeerLocationNtf, __VA_ARGS__)

#define unet_RangeNtf_FIELDS(F) \
  F(int32_t, from, 0) \
  F(int32_t, to, 0) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(float, range, NAN) \
  F(MaybeLong, offset, UnsetLong()) \
  F(array(double), location, NULL) \
  F(array(double), peerLocation, NULL) \
  F(array(uint8_t), data, NULL)
FJAGE_MESSAGE(unet_RangeNtf, "org.arl.unet.localization.RangeNtf", fjage_Performative_INFORM);
#define unet_new_RangeNtf(...) FJAGE_NEW_(unet_RangeNtf, __VA_ARGS__)

#define unet_RangeReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(bool, requestLocation, false) \
  F(array(uint8_t), data, NULL)
FJAGE_MESSAGE(unet_RangeReq, "org.arl.unet.localization.RangeReq", fjage_Performative_REQUEST);
#define unet_new_RangeReq(...) FJAGE_NEW_(unet_RangeReq, __VA_ARGS__)

#define unet_RespondReq_FIELDS(F) \
  F(int32_t, to, 0) \
  F(int32_t, type, 0) \
  F(int64_t, rxStartTime, 0) \
  F(array(uint8_t), data, NULL)
FJAGE_MESSAGE(unet_RespondReq, "org.arl.unet.localization.RespondReq", fjage_Performative_REQUEST);
#define unet_new_RespondReq(...) FJAGE_NEW_(unet_RespondReq, __VA_ARGS__)

#define unet_ReservationAcceptReq_FIELDS(F) \
  F(String, id, NULL) \
  F(array(uint8_t), payload, NULL)
FJAGE_MESSAGE(unet_ReservationAcceptReq, "org.arl.unet.mac.ReservationAcceptReq", fjage_Performative_REQUEST);
#define unet_new_ReservationAcceptReq(...) FJAGE_NEW_(unet_ReservationAcceptReq, __VA_ARGS__)

#define unet_ReservationCancelReq_FIELDS(F) \
  F(String, id, NULL)
FJAGE_MESSAGE(unet_ReservationCancelReq, "org.arl.unet.mac.ReservationCancelReq", fjage_Performative_REQUEST);
#define unet_new_ReservationCancelReq(...) FJAGE_NEW_(unet_ReservationCancelReq, __VA_ARGS__)

#define unet_ReservationNtf_FIELDS(F) \
  F(String, id, NULL) \
  F(float, duration, 0.0f) \
  F(MaybeLong, startTime, UnsetLong())
FJAGE_MESSAGE(unet_ReservationNtf, "org.arl.unet.mac.ReservationNtf", fjage_Performative_INFORM);
#define unet_new_ReservationNtf(...) FJAGE_NEW_(unet_ReservationNtf, __VA_ARGS__)

#define unet_ReservationReq_FIELDS(F) \
  F(int32_t, to, 0) \
  F(float, duration, 0.0f) \
  F(array(uint8_t), payload, NULL) \
  F(bool, reliable, false) \
  F(float, ttl, NAN) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL) \
  F(MaybeLong, startTime, UnsetLong())
FJAGE_MESSAGE(unet_ReservationReq, "org.arl.unet.mac.ReservationReq", fjage_Performative_REQUEST);
#define unet_new_ReservationReq(...) FJAGE_NEW_(unet_ReservationReq, __VA_ARGS__)

#define unet_ReservationRsp_FIELDS(F) \
  F(MaybeLong, estimatedStartTime, UnsetLong())
FJAGE_MESSAGE(unet_ReservationRsp, "org.arl.unet.mac.ReservationRsp", fjage_Performative_AGREE);
#define unet_new_ReservationRsp(...) FJAGE_NEW_(unet_ReservationRsp, __VA_ARGS__)

#define unet_ReservationStatusNtf_FIELDS(F) \
  F(int32_t, to, 0) \
  F(int32_t, from, -1) \
  F(enum(unet_ReservationStatus), status, unet_ReservationStatus_UNSET) \
  F(array(uint8_t), payload, NULL)
FJAGE_MESSAGE(unet_ReservationStatusNtf, "org.arl.unet.mac.ReservationStatusNtf", fjage_Performative_INFORM);
#define unet_new_ReservationStatusNtf(...) FJAGE_NEW_(unet_ReservationStatusNtf, __VA_ARGS__)

#define unet_TxAckReq_FIELDS(F) \
  F(String, requestID, NULL) \
  F(array(uint8_t), payload, NULL)
FJAGE_MESSAGE(unet_TxAckReq, "org.arl.unet.mac.TxAckReq", fjage_Performative_REQUEST);
#define unet_new_TxAckReq(...) FJAGE_NEW_(unet_TxAckReq, __VA_ARGS__)

#define unet_GetRouteReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(String, uuid, NULL) \
  F(bool, all, false)
FJAGE_MESSAGE(unet_GetRouteReq, "org.arl.unet.net.GetRouteReq", fjage_Performative_REQUEST);
#define unet_new_GetRouteReq(...) FJAGE_NEW_(unet_GetRouteReq, __VA_ARGS__)

#define unet_RouteDiscoveryNtf_FIELDS(F) \
  F(int32_t, to, 0) \
  F(int32_t, nextHop, -1) \
  F(AgentID, link, NULL) \
  F(bool, reliability, true) \
  F(int32_t, hops, 0) \
  F(list(int32_t), route, NULL)
FJAGE_MESSAGE(unet_RouteDiscoveryNtf, "org.arl.unet.net.RouteDiscoveryNtf", fjage_Performative_INFORM);
#define unet_new_RouteDiscoveryNtf(...) FJAGE_NEW_(unet_RouteDiscoveryNtf, __VA_ARGS__)

#define unet_RouteDiscoveryReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(int32_t, maxHops, 3) \
  F(int32_t, count, 3) \
  F(float, interval, 20.0f)
FJAGE_MESSAGE(unet_RouteDiscoveryReq, "org.arl.unet.net.RouteDiscoveryReq", fjage_Performative_REQUEST);
#define unet_new_RouteDiscoveryReq(...) FJAGE_NEW_(unet_RouteDiscoveryReq, __VA_ARGS__)

#define unet_RouteInfo_FIELDS(F) \
  F(enum(unet_RouteInfoOperation), op, unet_RouteInfoOperation_UNSET) \
  F(String, uuid, NULL) \
  F(MaybeInt, to, UnsetInt()) \
  F(MaybeInt, nextHop, UnsetInt()) \
  F(AgentID, link, NULL) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(MaybeInt, hops, UnsetInt()) \
  F(float, dataRate, NAN) \
  F(MaybeInt, MTU, UnsetInt()) \
  F(MaybeInt, RTU, UnsetInt()) \
  F(float, metric, NAN) \
  F(MaybeBool, enabled, UnsetBool()) \
  F(MaybeBool, auto_, UnsetBool(), "auto") \
  F(float, poll, NAN)
FJAGE_MESSAGE(unet_RouteInfo, "org.arl.unet.net.RouteInfo", fjage_Performative_INFORM);
#define unet_new_RouteInfo(...) FJAGE_NEW_(unet_RouteInfo, __VA_ARGS__)

#define unet_EditRouteReq_FIELDS(F) \
  F(enum(unet_RouteInfoOperation), op, unet_RouteInfoOperation_UNSET) \
  F(String, uuid, NULL) \
  F(MaybeInt, to, UnsetInt()) \
  F(MaybeInt, nextHop, UnsetInt()) \
  F(AgentID, link, NULL) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(MaybeInt, hops, UnsetInt()) \
  F(float, dataRate, NAN) \
  F(MaybeInt, MTU, UnsetInt()) \
  F(MaybeInt, RTU, UnsetInt()) \
  F(float, metric, NAN) \
  F(MaybeBool, enabled, UnsetBool()) \
  F(MaybeBool, auto_, UnsetBool(), "auto") \
  F(float, poll, NAN)
FJAGE_CHILD_MESSAGE(unet_EditRouteReq, unet_RouteInfo, "org.arl.unet.net.EditRouteReq", fjage_Performative_REQUEST);
#define unet_new_EditRouteReq(...) FJAGE_NEW_(unet_EditRouteReq, __VA_ARGS__)

#define unet_RouteChangeNtf_FIELDS(F) \
  F(enum(unet_RouteInfoOperation), op, unet_RouteInfoOperation_UNSET) \
  F(String, uuid, NULL) \
  F(MaybeInt, to, UnsetInt()) \
  F(MaybeInt, nextHop, UnsetInt()) \
  F(AgentID, link, NULL) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(MaybeInt, hops, UnsetInt()) \
  F(float, dataRate, NAN) \
  F(MaybeInt, MTU, UnsetInt()) \
  F(MaybeInt, RTU, UnsetInt()) \
  F(float, metric, NAN) \
  F(MaybeBool, enabled, UnsetBool()) \
  F(MaybeBool, auto_, UnsetBool(), "auto") \
  F(float, poll, NAN)
FJAGE_CHILD_MESSAGE(unet_RouteChangeNtf, unet_RouteInfo, "org.arl.unet.net.RouteChangeNtf", fjage_Performative_INFORM);
#define unet_new_RouteChangeNtf(...) FJAGE_NEW_(unet_RouteChangeNtf, __VA_ARGS__)

#define unet_RouteRsp_FIELDS(F) \
  F(enum(unet_RouteInfoOperation), op, unet_RouteInfoOperation_UNSET) \
  F(String, uuid, NULL) \
  F(MaybeInt, to, UnsetInt()) \
  F(MaybeInt, nextHop, UnsetInt()) \
  F(AgentID, link, NULL) \
  F(MaybeBool, reliability, UnsetBool()) \
  F(MaybeInt, hops, UnsetInt()) \
  F(float, dataRate, NAN) \
  F(MaybeInt, MTU, UnsetInt()) \
  F(MaybeInt, RTU, UnsetInt()) \
  F(float, metric, NAN) \
  F(MaybeBool, enabled, UnsetBool()) \
  F(MaybeBool, auto_, UnsetBool(), "auto") \
  F(float, poll, NAN)
FJAGE_CHILD_MESSAGE(unet_RouteRsp, unet_RouteInfo, "org.arl.unet.net.RouteRsp", fjage_Performative_INFORM);
#define unet_new_RouteRsp(...) FJAGE_NEW_(unet_RouteRsp, __VA_ARGS__)

#define unet_RouteTraceNtf_FIELDS(F) \
  F(int32_t, to, -1) \
  F(list(int32_t), trace, NULL)
FJAGE_MESSAGE(unet_RouteTraceNtf, "org.arl.unet.net.RouteTraceNtf", fjage_Performative_INFORM);
#define unet_new_RouteTraceNtf(...) FJAGE_NEW_(unet_RouteTraceNtf, __VA_ARGS__)

#define unet_RouteTraceReq_FIELDS(F) \
  F(int32_t, to, -1)
FJAGE_MESSAGE(unet_RouteTraceReq, "org.arl.unet.net.RouteTraceReq", fjage_Performative_REQUEST);
#define unet_new_RouteTraceReq(...) FJAGE_NEW_(unet_RouteTraceReq, __VA_ARGS__)

#define unet_BadFrameNtf_FIELDS(F) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(array(double), location, NULL) \
  F(array(uint8_t), bytes, NULL) \
  F(array(float), metrics, NULL) \
  F(int32_t, type, -1) \
  F(float, rssi, NAN) \
  F(String, schemeCode, NULL)
FJAGE_MESSAGE(unet_BadFrameNtf, "org.arl.unet.phy.BadFrameNtf", fjage_Performative_INFORM);
#define unet_new_BadFrameNtf(...) FJAGE_NEW_(unet_BadFrameNtf, __VA_ARGS__)

#define unet_FecDecodeReq_FIELDS(F) \
  F(int32_t, type, 2) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(array(double), location, NULL) \
  F(float, rssi, NAN) \
  F(array(float), metrics, NULL)
FJAGE_MESSAGE(unet_FecDecodeReq, "org.arl.unet.phy.FecDecodeReq", fjage_Performative_REQUEST);
#define unet_new_FecDecodeReq(...) FJAGE_NEW_(unet_FecDecodeReq, __VA_ARGS__)

#define unet_FrameToSignalReq_FIELDS(F) \
  F(array(uint8_t), data, NULL) \
  F(array(uint8_t), bytes, NULL) \
  F(int32_t, to, 0) \
  F(int32_t, from, 0) \
  F(int32_t, protocol, 0) \
  F(int32_t, type, 1)
FJAGE_MESSAGE(unet_FrameToSignalReq, "org.arl.unet.phy.FrameToSignalReq", fjage_Performative_REQUEST);
#define unet_new_FrameToSignalReq(...) FJAGE_NEW_(unet_FrameToSignalReq, __VA_ARGS__)

#define unet_RxFrameStartNtf_FIELDS(F) \
  F(MaybeLong, rxStartTime, UnsetLong()) \
  F(MaybeInt, rxDuration, UnsetInt()) \
  F(int32_t, type, -1) \
  F(float, detector, 0.0f)
FJAGE_MESSAGE(unet_RxFrameStartNtf, "org.arl.unet.phy.RxFrameStartNtf", fjage_Performative_INFORM);
#define unet_new_RxFrameStartNtf(...) FJAGE_NEW_(unet_RxFrameStartNtf, __VA_ARGS__)

#define unet_TxFrameStartNtf_FIELDS(F) \
  F(MaybeLong, txStartTime, UnsetLong()) \
  F(MaybeInt, txDuration, UnsetInt()) \
  F(int32_t, type, -1) \
  F(int32_t, to, -1)
FJAGE_MESSAGE(unet_TxFrameStartNtf, "org.arl.unet.phy.TxFrameStartNtf", fjage_Performative_INFORM);
#define unet_new_TxFrameStartNtf(...) FJAGE_NEW_(unet_TxFrameStartNtf, __VA_ARGS__)

#define unet_RemoteFileGetReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(String, filename, NULL) \
  F(String, localFilename, NULL) \
  F(String, credentials, NULL) \
  F(bool, progress, false) \
  F(bool, resume, true) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL)
FJAGE_MESSAGE(unet_RemoteFileGetReq, "org.arl.unet.remote.RemoteFileGetReq", fjage_Performative_REQUEST);
#define unet_new_RemoteFileGetReq(...) FJAGE_NEW_(unet_RemoteFileGetReq, __VA_ARGS__)

#define unet_RemoteFileNtf_FIELDS(F) \
  F(int32_t, from, -1) \
  F(array(uint8_t), data, NULL) \
  F(String, filename, NULL) \
  F(float, transferDuration, NAN)
FJAGE_MESSAGE(unet_RemoteFileNtf, "org.arl.unet.remote.RemoteFileNtf", fjage_Performative_INFORM);
#define unet_new_RemoteFileNtf(...) FJAGE_NEW_(unet_RemoteFileNtf, __VA_ARGS__)

#define unet_RemoteFilePutReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(array(uint8_t), data, NULL) \
  F(String, filename, NULL) \
  F(String, localFilename, NULL) \
  F(bool, resume, true) \
  F(bool, progress, false) \
  F(String, credentials, NULL) \
  F(enum(unet_Priority), priority, unet_Priority_NORMAL)
FJAGE_MESSAGE(unet_RemoteFilePutReq, "org.arl.unet.remote.RemoteFilePutReq", fjage_Performative_REQUEST);
#define unet_new_RemoteFilePutReq(...) FJAGE_NEW_(unet_RemoteFilePutReq, __VA_ARGS__)

#define unet_AboutToSleepNtf_FIELDS(F) \
  F(int64_t, scheduledNextWakeupTime, 0)
FJAGE_MESSAGE(unet_AboutToSleepNtf, "org.arl.unet.scheduler.AboutToSleepNtf", fjage_Performative_INFORM);
#define unet_new_AboutToSleepNtf(...) FJAGE_NEW_(unet_AboutToSleepNtf, __VA_ARGS__)

#define unet_AddScheduledTaskReq_FIELDS(F) \
  F(String, scheduler, NULL) \
  F(String, minute, "*") \
  F(String, hour, "*") \
  F(String, date, "*") \
  F(String, month, "*") \
  F(String, year, "*") \
  F(String, day, "*") \
  F(String, cmd, NULL) \
  F(String, shell, NULL) \
  F(bool, persist, true) \
  F(bool, repeat, true)
FJAGE_MESSAGE(unet_AddScheduledTaskReq, "org.arl.unet.scheduler.AddScheduledTaskReq", fjage_Performative_REQUEST);
#define unet_new_AddScheduledTaskReq(...) FJAGE_NEW_(unet_AddScheduledTaskReq, __VA_ARGS__)

#define unet_GetScheduleReq_FIELDS(F)
FJAGE_MESSAGE(unet_GetScheduleReq, "org.arl.unet.scheduler.GetScheduleReq", fjage_Performative_REQUEST);
#define unet_new_GetScheduleReq(...) FJAGE_NEW_(unet_GetScheduleReq, __VA_ARGS__)

#define unet_RemoveScheduledTaskReq_FIELDS(F) \
  F(String, id, NULL)
FJAGE_MESSAGE(unet_RemoveScheduledTaskReq, "org.arl.unet.scheduler.RemoveScheduledTaskReq", fjage_Performative_REQUEST);
#define unet_new_RemoveScheduledTaskReq(...) FJAGE_NEW_(unet_RemoveScheduledTaskReq, __VA_ARGS__)

/* tasks is not in the struct: a list of values of any type cannot be read in C yet. */
#define unet_ScheduledTaskRsp_FIELDS(F)
FJAGE_MESSAGE(unet_ScheduledTaskRsp, "org.arl.unet.scheduler.ScheduledTaskRsp", fjage_Performative_INFORM);
#define unet_new_ScheduledTaskRsp(...) FJAGE_NEW_(unet_ScheduledTaskRsp, __VA_ARGS__)

#define unet_SleepReq_FIELDS(F)
FJAGE_MESSAGE(unet_SleepReq, "org.arl.unet.scheduler.SleepReq", fjage_Performative_REQUEST);
#define unet_new_SleepReq(...) FJAGE_NEW_(unet_SleepReq, __VA_ARGS__)

#define unet_StayAwakeReq_FIELDS(F) \
  F(int32_t, seconds, 0)
FJAGE_MESSAGE(unet_StayAwakeReq, "org.arl.unet.scheduler.StayAwakeReq", fjage_Performative_REQUEST);
#define unet_new_StayAwakeReq(...) FJAGE_NEW_(unet_StayAwakeReq, __VA_ARGS__)

#define unet_WakeFromSleepNtf_FIELDS(F)
FJAGE_MESSAGE(unet_WakeFromSleepNtf, "org.arl.unet.scheduler.WakeFromSleepNtf", fjage_Performative_INFORM);
#define unet_new_WakeFromSleepNtf(...) FJAGE_NEW_(unet_WakeFromSleepNtf, __VA_ARGS__)

#define unet_SpeedTestReq_FIELDS(F) \
  F(int32_t, to, -1) \
  F(int32_t, count, 0)
FJAGE_MESSAGE(unet_SpeedTestReq, "org.arl.unet.utils.SpeedTestReq", fjage_Performative_REQUEST);
#define unet_new_SpeedTestReq(...) FJAGE_NEW_(unet_SpeedTestReq, __VA_ARGS__)

static inline void unet_registerMessages(void) {
  fjage_registerMessage(unet_AbnormalTerminationNtf_type());
  fjage_registerMessage(unet_AgentStartNtf_type());
  fjage_registerMessage(unet_AgentTerminationNtf_type());
  fjage_registerMessage(unet_RemoteSuccessNtf_type());
  fjage_registerMessage(unet_RemoteFailureNtf_type());
  fjage_registerMessage(unet_RxFrameNtf_type());
  fjage_registerMessage(unet_RxJanusFrameNtf_type());
  fjage_registerMessage(unet_RxSWiG1FrameNtf_type());
  fjage_registerMessage(unet_RemoteMessageNtf_type());
  fjage_registerMessage(unet_RemoteTextNtf_type());
  fjage_registerMessage(unet_DatagramTraceReq_type());
  fjage_registerMessage(unet_TxFrameReq_type());
  fjage_registerMessage(unet_TxJanusFrameReq_type());
  fjage_registerMessage(unet_TxSWiG1FrameReq_type());
  fjage_registerMessage(unet_RemoteMessageReq_type());
  fjage_registerMessage(unet_RemoteExecReq_type());
  fjage_registerMessage(unet_RemoteTextReq_type());
  fjage_registerMessage(unet_TxFrameNtf_type());
  fjage_registerMessage(unet_RxBasebandSignalNtf_type());
  fjage_registerMessage(unet_TxBasebandSignalReq_type());
  fjage_registerMessage(unet_SignalToFrameReq_type());
  fjage_registerMessage(unet_EditRouteReq_type());
  fjage_registerMessage(unet_RouteChangeNtf_type());
  fjage_registerMessage(unet_RouteRsp_type());
}

#ifndef UNET_NO_SHORT_NAMES

typedef unet_LinkActivity LinkActivity;
#define LinkActivity_names unet_LinkActivity_names
#define LinkActivity_UNSET unet_LinkActivity_UNSET
#define LinkActivity_TX unet_LinkActivity_TX
#define LinkActivity_RX unet_LinkActivity_RX

typedef unet_Priority Priority;
#define Priority_names unet_Priority_names
#define Priority_URGENT unet_Priority_URGENT
#define Priority_HIGH unet_Priority_HIGH
#define Priority_NORMAL unet_Priority_NORMAL
#define Priority_LOW unet_Priority_LOW
#define Priority_IDLE unet_Priority_IDLE

typedef unet_ReservationStatus ReservationStatus;
#define ReservationStatus_names unet_ReservationStatus_names
#define ReservationStatus_UNSET unet_ReservationStatus_UNSET
#define ReservationStatus_START unet_ReservationStatus_START
#define ReservationStatus_END unet_ReservationStatus_END
#define ReservationStatus_FAILURE unet_ReservationStatus_FAILURE
#define ReservationStatus_CANCEL unet_ReservationStatus_CANCEL
#define ReservationStatus_REQUEST unet_ReservationStatus_REQUEST

typedef unet_Robustness Robustness;
#define Robustness_names unet_Robustness_names
#define Robustness_ROBUST unet_Robustness_ROBUST
#define Robustness_NORMAL unet_Robustness_NORMAL

typedef unet_RouteInfoOperation RouteInfoOperation;
#define RouteInfoOperation_names unet_RouteInfoOperation_names
#define RouteInfoOperation_UNSET unet_RouteInfoOperation_UNSET
#define RouteInfoOperation_CREATE unet_RouteInfoOperation_CREATE
#define RouteInfoOperation_CHANGE unet_RouteInfoOperation_CHANGE
#define RouteInfoOperation_DELETE unet_RouteInfoOperation_DELETE

typedef unet_AgentLifecycleNtf AgentLifecycleNtf;
#define AgentLifecycleNtf_type unet_AgentLifecycleNtf_type
#define new_AgentLifecycleNtf unet_new_AgentLifecycleNtf

typedef unet_AbnormalTerminationNtf AbnormalTerminationNtf;
#define AbnormalTerminationNtf_type unet_AbnormalTerminationNtf_type
#define new_AbnormalTerminationNtf unet_new_AbnormalTerminationNtf

typedef unet_AgentStartNtf AgentStartNtf;
#define AgentStartNtf_type unet_AgentStartNtf_type
#define new_AgentStartNtf unet_new_AgentStartNtf

typedef unet_AgentTerminationNtf AgentTerminationNtf;
#define AgentTerminationNtf_type unet_AgentTerminationNtf_type
#define new_AgentTerminationNtf unet_new_AgentTerminationNtf

typedef unet_CancelReq CancelReq;
#define CancelReq_type unet_CancelReq_type
#define new_CancelReq unet_new_CancelReq

typedef unet_CapabilityListRsp CapabilityListRsp;
#define CapabilityListRsp_type unet_CapabilityListRsp_type
#define new_CapabilityListRsp unet_new_CapabilityListRsp

typedef unet_CapabilityReq CapabilityReq;
#define CapabilityReq_type unet_CapabilityReq_type
#define new_CapabilityReq unet_new_CapabilityReq

typedef unet_ClearReq ClearReq;
#define ClearReq_type unet_ClearReq_type
#define new_ClearReq unet_new_ClearReq

typedef unet_DatagramDeliveryNtf DatagramDeliveryNtf;
#define DatagramDeliveryNtf_type unet_DatagramDeliveryNtf_type
#define new_DatagramDeliveryNtf unet_new_DatagramDeliveryNtf

typedef unet_RemoteSuccessNtf RemoteSuccessNtf;
#define RemoteSuccessNtf_type unet_RemoteSuccessNtf_type
#define new_RemoteSuccessNtf unet_new_RemoteSuccessNtf

typedef unet_DatagramFailureNtf DatagramFailureNtf;
#define DatagramFailureNtf_type unet_DatagramFailureNtf_type
#define new_DatagramFailureNtf unet_new_DatagramFailureNtf

typedef unet_RemoteFailureNtf RemoteFailureNtf;
#define RemoteFailureNtf_type unet_RemoteFailureNtf_type
#define new_RemoteFailureNtf unet_new_RemoteFailureNtf

typedef unet_DatagramNtf DatagramNtf;
#define DatagramNtf_type unet_DatagramNtf_type
#define new_DatagramNtf unet_new_DatagramNtf

typedef unet_RxFrameNtf RxFrameNtf;
#define RxFrameNtf_type unet_RxFrameNtf_type
#define new_RxFrameNtf unet_new_RxFrameNtf

typedef unet_RxJanusFrameNtf RxJanusFrameNtf;
#define RxJanusFrameNtf_type unet_RxJanusFrameNtf_type
#define new_RxJanusFrameNtf unet_new_RxJanusFrameNtf

typedef unet_RxSWiG1FrameNtf RxSWiG1FrameNtf;
#define RxSWiG1FrameNtf_type unet_RxSWiG1FrameNtf_type
#define new_RxSWiG1FrameNtf unet_new_RxSWiG1FrameNtf

typedef unet_RemoteMessageNtf RemoteMessageNtf;
#define RemoteMessageNtf_type unet_RemoteMessageNtf_type
#define new_RemoteMessageNtf unet_new_RemoteMessageNtf

typedef unet_RemoteTextNtf RemoteTextNtf;
#define RemoteTextNtf_type unet_RemoteTextNtf_type
#define new_RemoteTextNtf unet_new_RemoteTextNtf

typedef unet_DatagramReq DatagramReq;
#define DatagramReq_type unet_DatagramReq_type
#define new_DatagramReq unet_new_DatagramReq

typedef unet_DatagramTraceReq DatagramTraceReq;
#define DatagramTraceReq_type unet_DatagramTraceReq_type
#define new_DatagramTraceReq unet_new_DatagramTraceReq

typedef unet_TxFrameReq TxFrameReq;
#define TxFrameReq_type unet_TxFrameReq_type
#define new_TxFrameReq unet_new_TxFrameReq

typedef unet_TxJanusFrameReq TxJanusFrameReq;
#define TxJanusFrameReq_type unet_TxJanusFrameReq_type
#define new_TxJanusFrameReq unet_new_TxJanusFrameReq

typedef unet_TxSWiG1FrameReq TxSWiG1FrameReq;
#define TxSWiG1FrameReq_type unet_TxSWiG1FrameReq_type
#define new_TxSWiG1FrameReq unet_new_TxSWiG1FrameReq

typedef unet_RemoteMessageReq RemoteMessageReq;
#define RemoteMessageReq_type unet_RemoteMessageReq_type
#define new_RemoteMessageReq unet_new_RemoteMessageReq

typedef unet_RemoteExecReq RemoteExecReq;
#define RemoteExecReq_type unet_RemoteExecReq_type
#define new_RemoteExecReq unet_new_RemoteExecReq

typedef unet_RemoteTextReq RemoteTextReq;
#define RemoteTextReq_type unet_RemoteTextReq_type
#define new_RemoteTextReq unet_new_RemoteTextReq

typedef unet_DatagramTransmissionNtf DatagramTransmissionNtf;
#define DatagramTransmissionNtf_type unet_DatagramTransmissionNtf_type
#define new_DatagramTransmissionNtf unet_new_DatagramTransmissionNtf

typedef unet_TxFrameNtf TxFrameNtf;
#define TxFrameNtf_type unet_TxFrameNtf_type
#define new_TxFrameNtf unet_new_TxFrameNtf

typedef unet_FailureNtf FailureNtf;
#define FailureNtf_type unet_FailureNtf_type
#define new_FailureNtf unet_new_FailureNtf

typedef unet_ParamChangeNtf ParamChangeNtf;
#define ParamChangeNtf_type unet_ParamChangeNtf_type
#define new_ParamChangeNtf unet_new_ParamChangeNtf

typedef unet_ProgressNtf ProgressNtf;
#define ProgressNtf_type unet_ProgressNtf_type
#define new_ProgressNtf unet_new_ProgressNtf

typedef unet_RefuseRsp RefuseRsp;
#define RefuseRsp_type unet_RefuseRsp_type
#define new_RefuseRsp unet_new_RefuseRsp

typedef unet_SystemNtf SystemNtf;
#define SystemNtf_type unet_SystemNtf_type
#define new_SystemNtf unet_new_SystemNtf

typedef unet_TestReportNtf TestReportNtf;
#define TestReportNtf_type unet_TestReportNtf_type
#define new_TestReportNtf unet_new_TestReportNtf

typedef unet_AddressAllocReq AddressAllocReq;
#define AddressAllocReq_type unet_AddressAllocReq_type
#define new_AddressAllocReq unet_new_AddressAllocReq

typedef unet_AddressAllocRsp AddressAllocRsp;
#define AddressAllocRsp_type unet_AddressAllocRsp_type
#define new_AddressAllocRsp unet_new_AddressAllocRsp

typedef unet_AddressResolutionReq AddressResolutionReq;
#define AddressResolutionReq_type unet_AddressResolutionReq_type
#define new_AddressResolutionReq unet_new_AddressResolutionReq

typedef unet_AddressResolutionRsp AddressResolutionRsp;
#define AddressResolutionRsp_type unet_AddressResolutionRsp_type
#define new_AddressResolutionRsp unet_new_AddressResolutionRsp

typedef unet_BasebandSignal BasebandSignal;
#define BasebandSignal_type unet_BasebandSignal_type
#define new_BasebandSignal unet_new_BasebandSignal

typedef unet_RxBasebandSignalNtf RxBasebandSignalNtf;
#define RxBasebandSignalNtf_type unet_RxBasebandSignalNtf_type
#define new_RxBasebandSignalNtf unet_new_RxBasebandSignalNtf

typedef unet_TxBasebandSignalReq TxBasebandSignalReq;
#define TxBasebandSignalReq_type unet_TxBasebandSignalReq_type
#define new_TxBasebandSignalReq unet_new_TxBasebandSignalReq

typedef unet_SignalToFrameReq SignalToFrameReq;
#define SignalToFrameReq_type unet_SignalToFrameReq_type
#define new_SignalToFrameReq unet_new_SignalToFrameReq

typedef unet_DetectionNtf DetectionNtf;
#define DetectionNtf_type unet_DetectionNtf_type
#define new_DetectionNtf unet_new_DetectionNtf

typedef unet_GetPreambleSignalReq GetPreambleSignalReq;
#define GetPreambleSignalReq_type unet_GetPreambleSignalReq_type
#define new_GetPreambleSignalReq unet_new_GetPreambleSignalReq

typedef unet_RecordBasebandSignalReq RecordBasebandSignalReq;
#define RecordBasebandSignalReq_type unet_RecordBasebandSignalReq_type
#define new_RecordBasebandSignalReq unet_new_RecordBasebandSignalReq

typedef unet_TxEndNtf TxEndNtf;
#define TxEndNtf_type unet_TxEndNtf_type
#define new_TxEndNtf unet_new_TxEndNtf

typedef unet_TxStartNtf TxStartNtf;
#define TxStartNtf_type unet_TxStartNtf_type
#define new_TxStartNtf unet_new_TxStartNtf

typedef unet_PMMSleepReq PMMSleepReq;
#define PMMSleepReq_type unet_PMMSleepReq_type
#define new_PMMSleepReq unet_new_PMMSleepReq

typedef unet_LinkActivityNtf LinkActivityNtf;
#define LinkActivityNtf_type unet_LinkActivityNtf_type
#define new_LinkActivityNtf unet_new_LinkActivityNtf

typedef unet_LinkPerformanceNtf LinkPerformanceNtf;
#define LinkPerformanceNtf_type unet_LinkPerformanceNtf_type
#define new_LinkPerformanceNtf unet_new_LinkPerformanceNtf

typedef unet_LinkSchemeNtf LinkSchemeNtf;
#define LinkSchemeNtf_type unet_LinkSchemeNtf_type
#define new_LinkSchemeNtf unet_new_LinkSchemeNtf

typedef unet_LinkSchemeReq LinkSchemeReq;
#define LinkSchemeReq_type unet_LinkSchemeReq_type
#define new_LinkSchemeReq unet_new_LinkSchemeReq

typedef unet_LinkStatusNtf LinkStatusNtf;
#define LinkStatusNtf_type unet_LinkStatusNtf_type
#define new_LinkStatusNtf unet_new_LinkStatusNtf

typedef unet_LinkTuneReq LinkTuneReq;
#define LinkTuneReq_type unet_LinkTuneReq_type
#define new_LinkTuneReq unet_new_LinkTuneReq

typedef unet_PredictPerformanceNtf PredictPerformanceNtf;
#define PredictPerformanceNtf_type unet_PredictPerformanceNtf_type
#define new_PredictPerformanceNtf unet_new_PredictPerformanceNtf

typedef unet_PredictPerformanceReq PredictPerformanceReq;
#define PredictPerformanceReq_type unet_PredictPerformanceReq_type
#define new_PredictPerformanceReq unet_new_PredictPerformanceReq

typedef unet_ProbeReq ProbeReq;
#define ProbeReq_type unet_ProbeReq_type
#define new_ProbeReq unet_new_ProbeReq

typedef unet_BeaconReq BeaconReq;
#define BeaconReq_type unet_BeaconReq_type
#define new_BeaconReq unet_new_BeaconReq

typedef unet_BearingNtf BearingNtf;
#define BearingNtf_type unet_BearingNtf_type
#define new_BearingNtf unet_new_BearingNtf

typedef unet_InterrogationNtf InterrogationNtf;
#define InterrogationNtf_type unet_InterrogationNtf_type
#define new_InterrogationNtf unet_new_InterrogationNtf

typedef unet_PeerLocationNtf PeerLocationNtf;
#define PeerLocationNtf_type unet_PeerLocationNtf_type
#define new_PeerLocationNtf unet_new_PeerLocationNtf

typedef unet_RangeNtf RangeNtf;
#define RangeNtf_type unet_RangeNtf_type
#define new_RangeNtf unet_new_RangeNtf

typedef unet_RangeReq RangeReq;
#define RangeReq_type unet_RangeReq_type
#define new_RangeReq unet_new_RangeReq

typedef unet_RespondReq RespondReq;
#define RespondReq_type unet_RespondReq_type
#define new_RespondReq unet_new_RespondReq

typedef unet_ReservationAcceptReq ReservationAcceptReq;
#define ReservationAcceptReq_type unet_ReservationAcceptReq_type
#define new_ReservationAcceptReq unet_new_ReservationAcceptReq

typedef unet_ReservationCancelReq ReservationCancelReq;
#define ReservationCancelReq_type unet_ReservationCancelReq_type
#define new_ReservationCancelReq unet_new_ReservationCancelReq

typedef unet_ReservationNtf ReservationNtf;
#define ReservationNtf_type unet_ReservationNtf_type
#define new_ReservationNtf unet_new_ReservationNtf

typedef unet_ReservationReq ReservationReq;
#define ReservationReq_type unet_ReservationReq_type
#define new_ReservationReq unet_new_ReservationReq

typedef unet_ReservationRsp ReservationRsp;
#define ReservationRsp_type unet_ReservationRsp_type
#define new_ReservationRsp unet_new_ReservationRsp

typedef unet_ReservationStatusNtf ReservationStatusNtf;
#define ReservationStatusNtf_type unet_ReservationStatusNtf_type
#define new_ReservationStatusNtf unet_new_ReservationStatusNtf

typedef unet_TxAckReq TxAckReq;
#define TxAckReq_type unet_TxAckReq_type
#define new_TxAckReq unet_new_TxAckReq

typedef unet_GetRouteReq GetRouteReq;
#define GetRouteReq_type unet_GetRouteReq_type
#define new_GetRouteReq unet_new_GetRouteReq

typedef unet_RouteDiscoveryNtf RouteDiscoveryNtf;
#define RouteDiscoveryNtf_type unet_RouteDiscoveryNtf_type
#define new_RouteDiscoveryNtf unet_new_RouteDiscoveryNtf

typedef unet_RouteDiscoveryReq RouteDiscoveryReq;
#define RouteDiscoveryReq_type unet_RouteDiscoveryReq_type
#define new_RouteDiscoveryReq unet_new_RouteDiscoveryReq

typedef unet_RouteInfo RouteInfo;
#define RouteInfo_type unet_RouteInfo_type
#define new_RouteInfo unet_new_RouteInfo

typedef unet_EditRouteReq EditRouteReq;
#define EditRouteReq_type unet_EditRouteReq_type
#define new_EditRouteReq unet_new_EditRouteReq

typedef unet_RouteChangeNtf RouteChangeNtf;
#define RouteChangeNtf_type unet_RouteChangeNtf_type
#define new_RouteChangeNtf unet_new_RouteChangeNtf

typedef unet_RouteRsp RouteRsp;
#define RouteRsp_type unet_RouteRsp_type
#define new_RouteRsp unet_new_RouteRsp

typedef unet_RouteTraceNtf RouteTraceNtf;
#define RouteTraceNtf_type unet_RouteTraceNtf_type
#define new_RouteTraceNtf unet_new_RouteTraceNtf

typedef unet_RouteTraceReq RouteTraceReq;
#define RouteTraceReq_type unet_RouteTraceReq_type
#define new_RouteTraceReq unet_new_RouteTraceReq

typedef unet_BadFrameNtf BadFrameNtf;
#define BadFrameNtf_type unet_BadFrameNtf_type
#define new_BadFrameNtf unet_new_BadFrameNtf

typedef unet_FecDecodeReq FecDecodeReq;
#define FecDecodeReq_type unet_FecDecodeReq_type
#define new_FecDecodeReq unet_new_FecDecodeReq

typedef unet_FrameToSignalReq FrameToSignalReq;
#define FrameToSignalReq_type unet_FrameToSignalReq_type
#define new_FrameToSignalReq unet_new_FrameToSignalReq

typedef unet_RxFrameStartNtf RxFrameStartNtf;
#define RxFrameStartNtf_type unet_RxFrameStartNtf_type
#define new_RxFrameStartNtf unet_new_RxFrameStartNtf

typedef unet_TxFrameStartNtf TxFrameStartNtf;
#define TxFrameStartNtf_type unet_TxFrameStartNtf_type
#define new_TxFrameStartNtf unet_new_TxFrameStartNtf

typedef unet_RemoteFileGetReq RemoteFileGetReq;
#define RemoteFileGetReq_type unet_RemoteFileGetReq_type
#define new_RemoteFileGetReq unet_new_RemoteFileGetReq

typedef unet_RemoteFileNtf RemoteFileNtf;
#define RemoteFileNtf_type unet_RemoteFileNtf_type
#define new_RemoteFileNtf unet_new_RemoteFileNtf

typedef unet_RemoteFilePutReq RemoteFilePutReq;
#define RemoteFilePutReq_type unet_RemoteFilePutReq_type
#define new_RemoteFilePutReq unet_new_RemoteFilePutReq

typedef unet_AboutToSleepNtf AboutToSleepNtf;
#define AboutToSleepNtf_type unet_AboutToSleepNtf_type
#define new_AboutToSleepNtf unet_new_AboutToSleepNtf

typedef unet_AddScheduledTaskReq AddScheduledTaskReq;
#define AddScheduledTaskReq_type unet_AddScheduledTaskReq_type
#define new_AddScheduledTaskReq unet_new_AddScheduledTaskReq

typedef unet_GetScheduleReq GetScheduleReq;
#define GetScheduleReq_type unet_GetScheduleReq_type
#define new_GetScheduleReq unet_new_GetScheduleReq

typedef unet_RemoveScheduledTaskReq RemoveScheduledTaskReq;
#define RemoveScheduledTaskReq_type unet_RemoveScheduledTaskReq_type
#define new_RemoveScheduledTaskReq unet_new_RemoveScheduledTaskReq

typedef unet_ScheduledTaskRsp ScheduledTaskRsp;
#define ScheduledTaskRsp_type unet_ScheduledTaskRsp_type
#define new_ScheduledTaskRsp unet_new_ScheduledTaskRsp

typedef unet_SleepReq SleepReq;
#define SleepReq_type unet_SleepReq_type
#define new_SleepReq unet_new_SleepReq

typedef unet_StayAwakeReq StayAwakeReq;
#define StayAwakeReq_type unet_StayAwakeReq_type
#define new_StayAwakeReq unet_new_StayAwakeReq

typedef unet_WakeFromSleepNtf WakeFromSleepNtf;
#define WakeFromSleepNtf_type unet_WakeFromSleepNtf_type
#define new_WakeFromSleepNtf unet_new_WakeFromSleepNtf

typedef unet_SpeedTestReq SpeedTestReq;
#define SpeedTestReq_type unet_SpeedTestReq_type
#define new_SpeedTestReq unet_new_SpeedTestReq

#endif /* !UNET_NO_SHORT_NAMES */

#endif /* !__cplusplus */

#endif /* UNETSOCKET_MESSAGES_H */
