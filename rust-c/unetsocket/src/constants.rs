//! Constants of UnetStack: addresses, protocol numbers, topics, services and MIME types.

/// Well-known node addresses.
pub struct Address;

impl Address {
    pub const BROADCAST: i32 = 0;
}

/// Well-known protocol numbers. A socket carries `DATA` and `USER` to `MAX`;
/// the numbers in between are reserved for the agents of the stack.
pub struct Protocol;

impl Protocol {
    pub const DATA: i32 = 0;
    pub const RANGING: i32 = 1;
    pub const LINK: i32 = 2;
    pub const REMOTE: i32 = 3;
    pub const MAC: i32 = 4;
    pub const ROUTING: i32 = 5;
    pub const TRANSPORT: i32 = 6;
    pub const ROUTE_MAINTENANCE: i32 = 7;
    pub const WORMHOLE: i32 = 8;
    pub const LINK2: i32 = 9;
    pub const ENCRYPTED_LINK: i32 = 10;
    pub const USER: i32 = 32;
    pub const MAX: i32 = 63;
}

/// Names of the topics that UnetStack agents publish on.
pub struct Topics;

impl Topics {
    pub const PARAMCHANGE: &str = "org.arl.unet.Topics.PARAMCHANGE";
    pub const LIFECYCLE: &str = "org.arl.unet.Topics.LIFECYCLE";
    pub const DATAGRAM: &str = "org.arl.unet.Topics.DATAGRAM";
    pub const SYSTEM: &str = "org.arl.unet.Topics.SYSTEM";
}

/// Names of the services that UnetStack agents provide.
pub struct Services;

impl Services {
    pub const NODE_INFO: &str = "org.arl.unet.Services.NODE_INFO";
    pub const ADDRESS_RESOLUTION: &str = "org.arl.unet.Services.ADDRESS_RESOLUTION";
    pub const DATAGRAM: &str = "org.arl.unet.Services.DATAGRAM";
    pub const PHYSICAL: &str = "org.arl.unet.Services.PHYSICAL";
    pub const RANGING: &str = "org.arl.unet.Services.RANGING";
    pub const BASEBAND: &str = "org.arl.unet.Services.BASEBAND";
    pub const LINK: &str = "org.arl.unet.Services.LINK";
    pub const LINK_TUNING: &str = "org.arl.unet.Services.LINK_TUNING";
    pub const MAC: &str = "org.arl.unet.Services.MAC";
    pub const ROUTING: &str = "org.arl.unet.Services.ROUTING";
    pub const ROUTE_MAINTENANCE: &str = "org.arl.unet.Services.ROUTE_MAINTENANCE";
    pub const TRANSPORT: &str = "org.arl.unet.Services.TRANSPORT";
    pub const REMOTE: &str = "org.arl.unet.Services.REMOTE";
    pub const SCHEDULER: &str = "org.arl.unet.Services.SCHEDULER";
    pub const DEVICE_INFO: &str = "org.arl.unet.Services.DEVICE_INFO";
    pub const DOA: &str = "org.arl.unet.Services.DOA";
    pub const SHELL: &str = "org.arl.fjage.shell.Services.SHELL";
}

/// Well-known MIME types for remote messages.
pub struct MimeType;

impl MimeType {
    pub const TEXT: &str = "text/plain";
    pub const BIN: &str = "application/octet-stream";
    pub const CMD: &str = "application/x-command";
    pub const CHAT: &str = "application/x-chat";
    pub const UDP_PORTAL: &str = "application/x-udp-portal";
}
