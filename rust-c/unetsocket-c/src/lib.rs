//! C interface to the UnetSocket API, declared in `unetsocket.h`.
//!
//! The library also exports the functions of the fjåge C gateway, so that a
//! program links only this library.

// Makes the linker keep the functions of the fjåge C gateway in this library.
use fjage_c as _;

use fjage::{FjageError, Result};
use fjage_c::handles::{
    CAgentID, CGateway, COptions, CType, agent_id_from_c, agent_id_to_c, borrowed_gateway,
    error_code, fjage_free, hand_out, message_from_c, message_to_c, options_from_c, text_to_c,
};
use std::ffi::{CStr, c_char, c_int, c_void};
use std::panic::{AssertUnwindSafe, catch_unwind};
use unetsocket::{Message, Priority, Robustness, SendMode, UnetSocket};

const OK: c_int = 0;
const NON_BLOCKING: c_int = 0;
const BLOCKING: c_int = -1;
const SEMI_BLOCKING: c_int = -2;
const NONE: i32 = -1;
const UNSET: c_int = -1;

pub struct CSocket {
    sock: UnetSocket,
    gateway: GatewayHandle,
}

struct GatewayHandle(*mut CGateway);

// The handle is only passed on to the program and released; the gateway behind it may be shared.
unsafe impl Send for GatewayHandle {}

impl Drop for GatewayHandle {
    fn drop(&mut self) {
        unsafe { fjage_free(self.0.cast()) };
    }
}

fn store(err: *mut c_int, code: c_int) {
    if let Some(err) = unsafe { err.as_mut() } {
        *err = code;
    }
}

fn guarded<T>(err: *mut c_int, fallback: T, call: impl FnOnce() -> Result<T>) -> T {
    let outcome = catch_unwind(AssertUnwindSafe(call)).unwrap_or_else(|_| {
        Err(FjageError::Protocol("the library failed unexpectedly".into()))
    });
    match outcome {
        Ok(value) => {
            store(err, OK);
            value
        }
        Err(e) => {
            store(err, error_code(&e));
            fallback
        }
    }
}

fn quiet<T>(fallback: T, call: impl FnOnce() -> Option<T>) -> T {
    catch_unwind(AssertUnwindSafe(call))
        .ok()
        .flatten()
        .unwrap_or(fallback)
}

fn invalid(what: &str) -> FjageError {
    FjageError::InvalidArgument(what.into())
}

unsafe fn socket<'a>(sock: *const CSocket) -> Option<&'a UnetSocket> {
    unsafe { sock.as_ref() }.map(|s| &s.sock)
}

unsafe fn checked<'a>(sock: *const CSocket) -> Result<&'a UnetSocket> {
    unsafe { socket(sock) }.ok_or_else(|| invalid("the socket is NULL"))
}

unsafe fn text<'a>(text: *const c_char) -> Option<&'a str> {
    if text.is_null() {
        return None;
    }
    unsafe { CStr::from_ptr(text) }.to_str().ok()
}

fn text_out(text: Option<String>) -> *mut c_char {
    text.map_or(std::ptr::null_mut(), |t| text_to_c(&t))
}

unsafe fn bytes<'a>(data: *const u8, length: usize) -> Result<&'a [u8]> {
    if length == 0 {
        Ok(&[])
    } else if data.is_null() {
        Err(invalid("the data is NULL"))
    } else {
        Ok(unsafe { std::slice::from_raw_parts(data, length) })
    }
}

/// # Safety
/// `hostname` is a C string and `options` is `NULL` or a `fjage_Options`.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_new_(
    hostname: *const c_char,
    port: i32,
    options: *const COptions,
    err: *mut c_int,
) -> *mut CSocket {
    guarded(err, std::ptr::null_mut(), || {
        let hostname = unsafe { text(hostname) }.ok_or_else(|| invalid("the host name is not text"))?;
        let port = u16::try_from(port).map_err(|_| invalid("the port is out of range"))?;
        let options = unsafe { options_from_c(options) }?;
        let sock = UnetSocket::with_options(hostname, port, options)?;
        let gateway = GatewayHandle(borrowed_gateway(sock.gateway()));
        Ok(hand_out(Box::new(CSocket { sock, gateway })))
    })
}

/// # Safety
/// `sock` is `NULL` or a socket from `new_UnetSocket()` that is not released. This holds for
/// every function below that takes a socket.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_close(sock: *mut CSocket) {
    quiet((), || unsafe { socket(sock) }.map(UnetSocket::close))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_isClosed(sock: *const CSocket) -> bool {
    quiet(true, || unsafe { socket(sock) }.map(UnetSocket::is_closed))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_bind(sock: *mut CSocket, protocol: i32) -> bool {
    quiet(false, || unsafe { socket(sock) }.map(|s| s.bind(protocol)))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_unbind(sock: *mut CSocket) {
    quiet((), || unsafe { socket(sock) }.map(UnetSocket::unbind))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_isBound(sock: *const CSocket) -> bool {
    quiet(false, || unsafe { socket(sock) }.map(UnetSocket::is_bound))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_connect(sock: *mut CSocket, to: i32, protocol: i32) -> bool {
    quiet(false, || unsafe { socket(sock) }.map(|s| s.connect(to, protocol)))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_disconnect(sock: *mut CSocket) {
    quiet((), || unsafe { socket(sock) }.map(UnetSocket::disconnect))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_isConnected(sock: *const CSocket) -> bool {
    quiet(false, || unsafe { socket(sock) }.map(UnetSocket::is_connected))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getLocalAddress(sock: *const CSocket, err: *mut c_int) -> i32 {
    guarded(err, NONE, || {
        Ok(unsafe { checked(sock) }?.local_address()?.unwrap_or(NONE))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getLocalProtocol(sock: *const CSocket) -> i32 {
    quiet(NONE, || unsafe { socket(sock) }.and_then(UnetSocket::local_protocol))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getRemoteAddress(sock: *const CSocket) -> i32 {
    quiet(NONE, || unsafe { socket(sock) }.and_then(UnetSocket::remote_address))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getRemoteProtocol(sock: *const CSocket) -> i32 {
    quiet(0, || unsafe { socket(sock) }.map(UnetSocket::remote_protocol))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setTimeout(sock: *mut CSocket, millis: i64) {
    quiet((), || unsafe { socket(sock) }.map(|s| s.set_timeout(millis)))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getTimeout(sock: *const CSocket) -> i64 {
    quiet(-1, || unsafe { socket(sock) }.map(UnetSocket::timeout))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setRequestTimeout(sock: *mut CSocket, millis: i64) {
    quiet((), || {
        let millis = u64::try_from(millis).ok()?;
        unsafe { socket(sock) }.map(|s| s.set_request_timeout(millis))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getRequestTimeout(sock: *const CSocket) -> i64 {
    quiet(0, || {
        unsafe { socket(sock) }.map(|s| i64::try_from(s.request_timeout()).unwrap_or(i64::MAX))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setSendMode(sock: *mut CSocket, mode: c_int) {
    quiet((), || {
        let mode = match mode {
            NON_BLOCKING => SendMode::NonBlocking,
            BLOCKING => SendMode::Blocking,
            SEMI_BLOCKING => SendMode::SemiBlocking,
            _ => return None,
        };
        unsafe { socket(sock) }.map(|s| s.set_send_mode(mode))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getSendMode(sock: *const CSocket) -> c_int {
    quiet(SEMI_BLOCKING, || {
        unsafe { socket(sock) }.map(|s| match s.send_mode() {
            SendMode::NonBlocking => NON_BLOCKING,
            SendMode::Blocking => BLOCKING,
            SendMode::SemiBlocking => SEMI_BLOCKING,
        })
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setTtl(sock: *mut CSocket, seconds: f32) {
    quiet((), || unsafe { socket(sock) }.map(|s| s.set_ttl(Some(seconds))))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getTtl(sock: *const CSocket) -> f32 {
    quiet(f32::NAN, || unsafe { socket(sock) }.and_then(UnetSocket::ttl))
}

fn value_at<T: Copy>(values: &[T], index: c_int) -> Option<T> {
    values.get(usize::try_from(index).ok()?).copied()
}

fn index_of<T: PartialEq>(values: &[T], value: T) -> Option<c_int> {
    c_int::try_from(values.iter().position(|v| *v == value)?).ok()
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setPriority(sock: *mut CSocket, priority: c_int) {
    quiet((), || {
        let priority = value_at(&Priority::VALUES, priority)?;
        unsafe { socket(sock) }.map(|s| s.set_priority(priority))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getPriority(sock: *const CSocket) -> c_int {
    let normal = index_of(&Priority::VALUES, Priority::Normal).unwrap_or(0);
    quiet(normal, || {
        index_of(&Priority::VALUES, unsafe { socket(sock) }?.priority())
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setRobustness(sock: *mut CSocket, robustness: c_int) {
    quiet((), || {
        let robustness = value_at(&Robustness::VALUES, robustness)?;
        unsafe { socket(sock) }.map(|s| s.set_robustness(robustness))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getRobustness(sock: *const CSocket) -> c_int {
    let normal = index_of(&Robustness::VALUES, Robustness::Normal).unwrap_or(0);
    quiet(normal, || {
        index_of(&Robustness::VALUES, unsafe { socket(sock) }?.robustness())
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setReliability_(sock: *mut CSocket, reliability: c_int) {
    quiet((), || {
        let reliability = (reliability >= 0).then_some(reliability != 0);
        unsafe { socket(sock) }.map(|s| s.set_reliability(reliability))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getReliability_(sock: *const CSocket) -> c_int {
    quiet(UNSET, || {
        unsafe { socket(sock) }.map(|s| s.reliability().map_or(UNSET, c_int::from))
    })
}

macro_rules! text_attribute {
    ($getter:ident, $setter:ident, $get:ident, $set:ident) => {
        /// # Safety
        /// `value` is `NULL` or a C string.
        #[unsafe(no_mangle)]
        pub unsafe extern "C" fn $setter(sock: *mut CSocket, value: *const c_char) {
            quiet((), || {
                let given = unsafe { text(value) };
                if given.is_none() && !value.is_null() {
                    return Some(());
                }
                unsafe { socket(sock) }.map(|s| s.$set(given))
            })
        }

        #[unsafe(no_mangle)]
        pub unsafe extern "C" fn $getter(sock: *const CSocket) -> *mut c_char {
            quiet(std::ptr::null_mut(), || {
                unsafe { socket(sock) }.map(|s| text_out(s.$get()))
            })
        }
    };
}

text_attribute!(UnetSocket_getRoute, UnetSocket_setRoute, route, set_route);
text_attribute!(UnetSocket_getMimeType, UnetSocket_setMimeType, mime_type, set_mime_type);
text_attribute!(
    UnetSocket_getMessageClass,
    UnetSocket_setMessageClass,
    message_class,
    set_message_class
);
text_attribute!(
    UnetSocket_getRemoteRecipient,
    UnetSocket_setRemoteRecipient,
    remote_recipient,
    set_remote_recipient
);
text_attribute!(UnetSocket_getMailbox, UnetSocket_setMailbox, mailbox, set_mailbox);

/// # Safety
/// `provider` is `NULL` or an agent ID that is not released.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_setServiceProvider(
    sock: *mut CSocket,
    provider: *const CAgentID,
) {
    quiet((), || {
        let provider = unsafe { agent_id_from_c(provider) }.cloned();
        unsafe { socket(sock) }.map(|s| s.set_service_provider(provider))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getServiceProvider(
    sock: *const CSocket,
    err: *mut c_int,
) -> *mut CAgentID {
    guarded(err, std::ptr::null_mut(), || {
        let provider = unsafe { checked(sock) }?.service_provider()?;
        Ok(provider.map_or(std::ptr::null_mut(), agent_id_to_c))
    })
}

/// # Safety
/// `data` points to `length` bytes, or `length` is 0.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_send(
    sock: *mut CSocket,
    data: *const u8,
    length: usize,
    err: *mut c_int,
) -> bool {
    guarded(err, false, || {
        unsafe { checked(sock) }?.send(unsafe { bytes(data, length) }?)
    })
}

/// # Safety
/// `data` points to `length` bytes, or `length` is 0.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_sendTo(
    sock: *mut CSocket,
    data: *const u8,
    length: usize,
    to: i32,
    protocol: i32,
    err: *mut c_int,
) -> bool {
    guarded(err, false, || {
        unsafe { checked(sock) }?.send_to(unsafe { bytes(data, length) }?, to, protocol)
    })
}

/// # Safety
/// `req` is `NULL` or a message struct of the header.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_sendRequest_(
    sock: *mut CSocket,
    req: *mut c_void,
    err: *mut c_int,
) -> bool {
    guarded(err, false, || {
        let sock = unsafe { checked(sock) }?;
        let req = unsafe { message_from_c(req) }
            .ok_or_else(|| invalid("the request is NULL or not a message"))?;
        sock.send_request(&req)
    })
}

/// # Safety
/// `kind` is the message type of `DatagramNtf` from the header.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_receive_(
    sock: *mut CSocket,
    kind: *const CType,
    err: *mut c_int,
) -> *mut c_void {
    guarded(err, std::ptr::null_mut(), || {
        let ntf = unsafe { checked(sock) }?.receive()?;
        Ok(ntf.map_or(std::ptr::null_mut(), |ntf| unsafe {
            message_to_c(ntf.encode(), kind)
        }))
    })
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_cancel(sock: *mut CSocket) {
    quiet((), || unsafe { socket(sock) }.map(UnetSocket::cancel))
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_getGateway(sock: *const CSocket) -> *mut CGateway {
    unsafe { sock.as_ref() }.map_or(std::ptr::null_mut(), |s| s.gateway.0)
}

/// # Safety
/// `node_name` is a C string.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn UnetSocket_host(
    sock: *const CSocket,
    node_name: *const c_char,
    err: *mut c_int,
) -> i32 {
    guarded(err, NONE, || {
        let name = unsafe { text(node_name) }.ok_or_else(|| invalid("the node name is not text"))?;
        Ok(unsafe { checked(sock) }?.host(name)?.unwrap_or(NONE))
    })
}
