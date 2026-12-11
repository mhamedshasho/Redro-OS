use serde::Deserialize;
use serde_json::Value;
use std::fmt;

pub const PROTOCOL_VERSION: u8 = 1;
pub const MAX_MESSAGE_BYTES: usize = 16 * 1024;
pub const MAX_REQUEST_ID_BYTES: usize = 64;
pub const MAX_DESKTOP_ID_BYTES: usize = 255;

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum BridgeMethod {
    SystemGetStatus,
    AppsList,
    AppsLaunch { desktop_id: String },
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ValidatedRequest {
    pub request_id: String,
    pub method: BridgeMethod,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum ValidationError {
    MessageTooLarge,
    InvalidJson,
    InvalidEnvelope,
    UnsupportedVersion,
    InvalidRequestId,
    UnknownMethod,
    InvalidParameters,
    InvalidDesktopId,
}

impl fmt::Display for ValidationError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        let message = match self {
            Self::MessageTooLarge => "message exceeds the allowed size",
            Self::InvalidJson => "message is not valid JSON",
            Self::InvalidEnvelope => "request envelope is invalid",
            Self::UnsupportedVersion => "protocol version is unsupported",
            Self::InvalidRequestId => "request identifier is invalid",
            Self::UnknownMethod => "method is not supported",
            Self::InvalidParameters => "method parameters are invalid",
            Self::InvalidDesktopId => "desktop entry identifier is invalid",
        };
        f.write_str(message)
    }
}

impl std::error::Error for ValidationError {}

#[derive(Deserialize)]
#[serde(deny_unknown_fields)]
struct RawRequest {
    version: u8,
    #[serde(rename = "requestId")]
    request_id: String,
    method: String,
    params: Value,
}

pub fn validate_request(input: &[u8]) -> Result<ValidatedRequest, ValidationError> {
    if input.len() > MAX_MESSAGE_BYTES {
        return Err(ValidationError::MessageTooLarge);
    }

    let raw: RawRequest =
        serde_json::from_slice(input).map_err(|_| ValidationError::InvalidJson)?;

    if raw.version != PROTOCOL_VERSION {
        return Err(ValidationError::UnsupportedVersion);
    }

    if raw.request_id.is_empty()
        || raw.request_id.len() > MAX_REQUEST_ID_BYTES
        || !raw.request_id.bytes().all(|byte| {
            byte.is_ascii_alphanumeric() || b"._:-".contains(&byte)
        })
    {
        return Err(ValidationError::InvalidRequestId);
    }

    let method = match raw.method.as_str() {
        "system.getStatus" | "apps.list" => {
            let params = raw.params.as_object().ok_or(ValidationError::InvalidParameters)?;
            if !params.is_empty() {
                return Err(ValidationError::InvalidParameters);
            }
            if raw.method == "system.getStatus" {
                BridgeMethod::SystemGetStatus
            } else {
                BridgeMethod::AppsList
            }
        }
        "apps.launch" => {
            let params = raw.params.as_object().ok_or(ValidationError::InvalidParameters)?;
            if params.len() != 1 {
                return Err(ValidationError::InvalidParameters);
            }
            let desktop_id = params
                .get("desktopId")
                .and_then(Value::as_str)
                .ok_or(ValidationError::InvalidParameters)?;
            if !is_valid_desktop_id(desktop_id) {
                return Err(ValidationError::InvalidDesktopId);
            }
            BridgeMethod::AppsLaunch {
                desktop_id: desktop_id.to_owned(),
            }
        }
        _ => return Err(ValidationError::UnknownMethod),
    };

    Ok(ValidatedRequest {
        request_id: raw.request_id,
        method,
    })
}

fn is_valid_desktop_id(value: &str) -> bool {
    value.len() <= MAX_DESKTOP_ID_BYTES
        && value.ends_with(".desktop")
        && value.len() > ".desktop".len()
        && value.bytes().all(|byte| {
            byte.is_ascii_alphanumeric() || b"._+-".contains(&byte)
        })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn accepts_status_request() {
        let request = br#"{"version":1,"requestId":"req-1","method":"system.getStatus","params":{}}"#;
        let parsed = validate_request(request).unwrap();
        assert_eq!(parsed.request_id, "req-1");
        assert_eq!(parsed.method, BridgeMethod::SystemGetStatus);
    }

    #[test]
    fn accepts_application_launch_identifier() {
        let request = br#"{"version":1,"requestId":"launch_2","method":"apps.launch","params":{"desktopId":"org.example.Editor.desktop"}}"#;
        assert_eq!(
            validate_request(request).unwrap().method,
            BridgeMethod::AppsLaunch {
                desktop_id: "org.example.Editor.desktop".to_owned()
            }
        );
    }

    #[test]
    fn rejects_unknown_fields() {
        let request = br#"{"version":1,"requestId":"x","method":"apps.list","params":{},"shell":"id"}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidJson));
    }

    #[test]
    fn rejects_extra_parameters() {
        let request = br#"{"version":1,"requestId":"x","method":"apps.list","params":{"path":"/etc"}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidParameters));
    }

    #[test]
    fn rejects_shell_like_desktop_identifier() {
        let request = br#"{"version":1,"requestId":"x","method":"apps.launch","params":{"desktopId":"../../bin/sh.desktop"}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidDesktopId));
    }

    #[test]
    fn rejects_unsupported_version() {
        let request = br#"{"version":2,"requestId":"x","method":"apps.list","params":{}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::UnsupportedVersion));
    }

    #[test]
    fn rejects_oversized_payload() {
        let request = vec![b'a'; MAX_MESSAGE_BYTES + 1];
        assert_eq!(validate_request(&request), Err(ValidationError::MessageTooLarge));
    }
}


#[no_mangle]
pub unsafe extern "C" fn redro_bridge_validate_request(
    input: *const u8,
    input_len: usize,
) -> i32 {
    if input.is_null() || input_len == 0 || input_len > MAX_MESSAGE_BYTES {
        return match validate_request(&[]) {
            Err(ValidationError::MessageTooLarge) => 1,
            _ => 1,
        };
    }

    let bytes = std::slice::from_raw_parts(input, input_len);
    match validate_request(bytes) {
        Ok(_) => 0,
        Err(ValidationError::MessageTooLarge) => 1,
        Err(ValidationError::InvalidJson) => 2,
        Err(ValidationError::InvalidEnvelope) => 3,
        Err(ValidationError::UnsupportedVersion) => 4,
        Err(ValidationError::InvalidRequestId) => 5,
        Err(ValidationError::UnknownMethod) => 6,
        Err(ValidationError::InvalidParameters) => 7,
        Err(ValidationError::InvalidDesktopId) => 8,
    }
}

#[cfg(test)]
mod contract_edge_tests {
    use super::*;

    #[test]
    fn rejects_empty_request_identifier() {
        let request = br#"{"version":1,"requestId":"","method":"apps.list","params":{}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidRequestId));
    }

    #[test]
    fn rejects_request_identifier_with_spaces() {
        let request = br#"{"version":1,"requestId":"bad id","method":"apps.list","params":{}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidRequestId));
    }

    #[test]
    fn rejects_unknown_method() {
        let request = br#"{"version":1,"requestId":"x","method":"system.runCommand","params":{}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::UnknownMethod));
    }

    #[test]
    fn rejects_non_object_parameters() {
        let request = br#"{"version":1,"requestId":"x","method":"apps.list","params":[]}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidParameters));
    }

    #[test]
    fn rejects_launch_with_extra_parameter() {
        let request = br#"{"version":1,"requestId":"x","method":"apps.launch","params":{"desktopId":"org.example.App.desktop","extra":true}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidParameters));
    }

    #[test]
    fn rejects_desktop_identifier_without_suffix() {
        let request = br#"{"version":1,"requestId":"x","method":"apps.launch","params":{"desktopId":"org.example.App"}}"#;
        assert_eq!(validate_request(request), Err(ValidationError::InvalidDesktopId));
    }

    #[test]
    fn rejects_malformed_json() {
        assert_eq!(validate_request(br#"{"version":1"#), Err(ValidationError::InvalidJson));
    }
}


#[cfg(test)]
mod ffi_tests {
    use super::*;

    #[test]
    fn c_abi_validator_accepts_valid_request() {
        let request = br#"{"version":1,"requestId":"ffi-1","method":"apps.list","params":{}}"#;
        let result = unsafe {
            redro_bridge_validate_request(request.as_ptr(), request.len())
        };
        assert_eq!(result, 0);
    }

    #[test]
    fn c_abi_validator_rejects_null_and_empty_input() {
        assert_ne!(unsafe { redro_bridge_validate_request(std::ptr::null(), 0) }, 0);
        assert_ne!(unsafe { redro_bridge_validate_request([].as_ptr(), 0) }, 0);
    }
}


#[cfg(test)]
mod identifier_boundary_tests {
    use super::*;

    #[test]
    fn accepts_maximum_length_request_identifier() {
        let request_id = "a".repeat(MAX_REQUEST_ID_BYTES);
        let request = format!(
            r#"{{"version":1,"requestId":"{}","method":"apps.list","params":{{}}}}"#,
            request_id
        );
        assert_eq!(validate_request(request.as_bytes()).unwrap().request_id, request_id);
    }

    #[test]
    fn rejects_request_identifier_over_maximum_length() {
        let request_id = "a".repeat(MAX_REQUEST_ID_BYTES + 1);
        let request = format!(
            r#"{{"version":1,"requestId":"{}","method":"apps.list","params":{{}}}}"#,
            request_id
        );
        assert_eq!(validate_request(request.as_bytes()), Err(ValidationError::InvalidRequestId));
    }

    #[test]
    fn accepts_maximum_length_desktop_identifier() {
        let prefix = "a".repeat(MAX_DESKTOP_ID_BYTES - ".desktop".len());
        let desktop_id = format!("{}{}", prefix, ".desktop");
        let request = format!(
            r#"{{"version":1,"requestId":"boundary","method":"apps.launch","params":{{"desktopId":"{}"}}}}"#,
            desktop_id
        );
        assert_eq!(
            validate_request(request.as_bytes()).unwrap().method,
            BridgeMethod::AppsLaunch { desktop_id }
        );
    }

    #[test]
    fn rejects_desktop_identifier_over_maximum_length() {
        let prefix = "a".repeat(MAX_DESKTOP_ID_BYTES - ".desktop".len() + 1);
        let desktop_id = format!("{}{}", prefix, ".desktop");
        let request = format!(
            r#"{{"version":1,"requestId":"boundary","method":"apps.launch","params":{{"desktopId":"{}"}}}}"#,
            desktop_id
        );
        assert_eq!(validate_request(request.as_bytes()), Err(ValidationError::InvalidDesktopId));
    }
}


#[cfg(test)]
mod ffi_error_code_tests {
    use super::*;

    #[test]
    fn c_abi_validator_matches_documented_error_codes() {
        let cases: &[(&[u8], i32)] = &[
            (br#"{"version":2,"requestId":"x","method":"apps.list","params":{}}"#, 4),
            (br#"{"version":1,"requestId":"","method":"apps.list","params":{}}"#, 5),
            (br#"{"version":1,"requestId":"x","method":"unknown","params":{}}"#, 6),
            (br#"{"version":1,"requestId":"x","method":"apps.list","params":{"extra":true}}"#, 7),
            (br#"{"version":1,"requestId":"x","method":"apps.launch","params":{"desktopId":"../bad.desktop"}}"#, 8),
        ];
        for (request, expected) in cases {
            let actual = unsafe {
                redro_bridge_validate_request(request.as_ptr(), request.len())
            };
            assert_eq!(actual, *expected);
        }
        let malformed = br#"{"version":"invalid"}"#;
        assert_eq!(
            unsafe { redro_bridge_validate_request(malformed.as_ptr(), malformed.len()) },
            2
        );
    }

    #[test]
    fn c_abi_validator_rejects_oversized_input_with_code_one() {
        let request = vec![b'a'; MAX_MESSAGE_BYTES + 1];
        assert_eq!(
            unsafe { redro_bridge_validate_request(request.as_ptr(), request.len()) },
            1
        );
    }
}
