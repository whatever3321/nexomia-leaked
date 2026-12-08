use chacha20poly1305::aead::{Aead, KeyInit};
use chacha20poly1305::{ChaCha20Poly1305, Key, Nonce};

pub struct SiteMaterial {
    pub key: [u8; 32],
    pub nonce: [u8; 12],
    pub ciphertext_and_tag: Vec<u8>,
}

pub fn build_site_material_inline(encoded: &[u64], mut keystream_unresolved: impl FnMut(usize) -> u64) -> Vec<u8> {
    let mut out = Vec::with_capacity(encoded.len() * 8);
    for (i, word) in encoded.iter().enumerate() {
        out.extend_from_slice(&(word ^ keystream_unresolved(i)).to_le_bytes());
    }
    out
}

pub fn decrypt_string_0x140030580(out: &mut Vec<u8>, key: &[u8; 32], nonce: &[u8; 12], ct: &[u8]) -> bool {
    let aead = ChaCha20Poly1305::new(Key::from_slice(key));
    match aead.decrypt(Nonce::from_slice(nonce), ct) {
        Ok(p) => {
            *out = p;
            true
        }
        Err(_) => false,
    }
}

pub fn protected_literal(m: &SiteMaterial) -> String {
    let mut out = Vec::new();
    if decrypt_string_0x140030580(&mut out, &m.key, &m.nonce, &m.ciphertext_and_tag) {
        String::from_utf8(out).unwrap_or_default()
    } else {
        String::new()
    }
}
