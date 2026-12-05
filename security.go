package awazirapdf

/*
#include <stdlib.h>
#include <string.h>
#include "awazira_pdf.h"

// The security calls, with handles as uintptr_t (see awazirapdf.go).
static awz_status go_document_open_with_options(const uint8_t *data, size_t length, const awz_open_options *options, uintptr_t *out) { return awz_document_open_with_options(data, length, options, (awz_document **)out); }
static awz_status go_document_open_file_with_options(const char *path, const awz_open_options *options, uintptr_t *out) { return awz_document_open_file_with_options(path, options, (awz_document **)out); }
static awz_status go_document_security(uintptr_t d, char **json, size_t *length) { return awz_document_security((awz_document *)d, json, length); }
static awz_status go_document_save_encrypted(uintptr_t d, const awz_encryption_options *options, uint8_t **pdf, size_t *length) { return awz_document_save_encrypted((awz_document *)d, options, pdf, length); }
static awz_status go_document_save_encrypted_for_recipients(uintptr_t d, const awz_recipient_encryption_options *options, uint8_t **pdf, size_t *length) { return awz_document_save_encrypted_for_recipients((awz_document *)d, options, pdf, length); }
static awz_status go_document_save_decrypted(uintptr_t d, uint8_t **pdf, size_t *length) { return awz_document_save_decrypted((awz_document *)d, pdf, length); }
static awz_status go_document_sign(uintptr_t d, const awz_signature_options *options, uint8_t **pdf, size_t *length) { return awz_document_sign((awz_document *)d, options, pdf, length); }
static awz_status go_document_signatures(uintptr_t d, const awz_verify_options *options, char **json, size_t *length) { return awz_document_signatures((awz_document *)d, options, json, length); }
static awz_status go_signing_batch_new(const awz_signature_options *options, const awz_external_signer *signer, uintptr_t *out) { return awz_signing_batch_new(options, signer, (awz_signing_batch **)out); }
static awz_status go_signing_batch_add(uintptr_t b, const uint8_t *data, size_t length) { return awz_signing_batch_add((awz_signing_batch *)b, data, length); }
static awz_status go_signing_batch_prepare(uintptr_t b, size_t *count) { return awz_signing_batch_prepare((awz_signing_batch *)b, count); }
static awz_status go_signing_batch_hash(uintptr_t b, size_t index, uint8_t **hash, size_t *length) { return awz_signing_batch_hash((awz_signing_batch *)b, index, hash, length); }
static awz_status go_signing_batch_set_signature(uintptr_t b, size_t index, const uint8_t *value, size_t length) { return awz_signing_batch_set_signature((awz_signing_batch *)b, index, value, length); }
static awz_status go_signing_batch_finish(uintptr_t b) { return awz_signing_batch_finish((awz_signing_batch *)b); }
static awz_status go_signing_batch_result(uintptr_t b, size_t index, uint8_t **pdf, size_t *length) { return awz_signing_batch_result((awz_signing_batch *)b, index, pdf, length); }
static void go_signing_batch_free(uintptr_t b) { awz_signing_batch_free((awz_signing_batch *)b); }
*/
import "C"

import (
	"bytes"
	"fmt"
	"unsafe"
)

// Permission says what the user password of an encrypted file allows. Combine them with |.
type Permission uint32

// The permissions. PermissionNone, the zero value, is view only.
const (
	PermissionNone                 Permission = 0
	PermissionPrint                Permission = C.AWZ_PERMISSION_PRINT                  // print, at low resolution without PermissionPrintHighQuality
	PermissionModify               Permission = C.AWZ_PERMISSION_MODIFY                 // change the content in other ways
	PermissionCopy                 Permission = C.AWZ_PERMISSION_COPY                   // copy or extract text and graphics
	PermissionAnnotate             Permission = C.AWZ_PERMISSION_ANNOTATE               // add or change comments, and fill in forms
	PermissionFillForms            Permission = C.AWZ_PERMISSION_FILL_FORMS             // fill in existing form fields
	PermissionCopyForAccessibility Permission = C.AWZ_PERMISSION_COPY_FOR_ACCESSIBILITY // extract text for accessibility
	PermissionAssemble             Permission = C.AWZ_PERMISSION_ASSEMBLE               // insert, rotate and delete pages
	PermissionPrintHighQuality     Permission = C.AWZ_PERMISSION_PRINT_HIGH_QUALITY     // print at full quality
	PermissionAll                  Permission = C.AWZ_PERMISSION_ALL                    // every permission
)

// PadesLevel is the PAdES baseline level of a new signature.
type PadesLevel int

// The PAdES levels. PadesB, the zero value, needs no network.
const (
	PadesB   PadesLevel = C.AWZ_PADES_BASELINE_B   // the signature with the certificate
	PadesT   PadesLevel = C.AWZ_PADES_BASELINE_T   // with a time-stamp from the time-stamping service
	PadesLT  PadesLevel = C.AWZ_PADES_BASELINE_LT  // with the validation data a later check needs
	PadesLTA PadesLevel = C.AWZ_PADES_BASELINE_LTA // with a document time-stamp over everything
)

// Certification says whether a new signature certifies the document, and which changes it allows.
type Certification int

// The certifications. CertifyNone, the zero value, makes an approval signature.
const (
	CertifyNone                      Certification = C.AWZ_CERTIFY_NONE                         // an approval signature
	CertifyNoChanges                 Certification = C.AWZ_CERTIFY_NO_CHANGES                   // no changes
	CertifyFormFilling               Certification = C.AWZ_CERTIFY_FORM_FILLING                 // form filling and more signatures
	CertifyFormFillingAndAnnotations Certification = C.AWZ_CERTIFY_FORM_FILLING_AND_ANNOTATIONS // form filling, signatures and comments
)

// OpenOptions opens an encrypted file: give the password, or a PKCS#12 file with the certificate
// the file is encrypted for.
//
// Each password can come as a string or as UTF-8 bytes (the fields that end in Bytes). Go cannot
// overwrite a string, but the caller can overwrite the bytes after the call. Set one of the two,
// not both. The package overwrites its own C copies before the call returns.
type OpenOptions struct {
	Password              string // the user or the owner password
	PasswordBytes         []byte // the user or the owner password as UTF-8 bytes, in place of Password
	PKCS12                []byte // a PKCS#12 file (.p12 or .pfx) with the certificate and its private key
	PKCS12Password        string // the password of PKCS12
	PKCS12PasswordBytes   []byte // the password of PKCS12 as UTF-8 bytes, in place of PKCS12Password
	AllowLegacyEncryption bool   // decrypt files with old ciphers (RC4, AES-128)
}

// Encryption is a new AES-256 password encryption. The passwords take a string or UTF-8 bytes,
// as in OpenOptions.
type Encryption struct {
	UserPassword       string      // opens the file with Permissions; without one, anyone opens the file
	UserPasswordBytes  []byte      // UserPassword as UTF-8 bytes, in place of UserPassword
	OwnerPassword      string      // opens the file with every permission; without one, nobody knows it
	OwnerPasswordBytes []byte      // OwnerPassword as UTF-8 bytes, in place of OwnerPassword
	Permissions        *Permission // what the user password allows; every permission when nil
	PlainMetadata      bool        // leave the XMP metadata unencrypted
	AttachmentsOnly    bool        // encrypt only the attached files; it needs a user password
}

// HashAlgorithm is the hash algorithm of a batch signature: it hashes the document and the signed
// attributes.
type HashAlgorithm int

// The hash algorithms. HashSHA256, the zero value, is the default.
const (
	HashSHA256 HashAlgorithm = C.AWZ_HASH_SHA256 // each hash is 32 bytes
	HashSHA384 HashAlgorithm = C.AWZ_HASH_SHA384 // each hash is 48 bytes
	HashSHA512 HashAlgorithm = C.AWZ_HASH_SHA512 // each hash is 64 bytes
)

// KeyTransport says how the file key is wrapped for each RSA recipient of a file encrypted for
// certificate holders. An EC recipient always gets key agreement.
type KeyTransport int

// The key transports. KeyTransportRSAPKCS1, the zero value, is what PDF viewers expect.
const (
	KeyTransportRSAPKCS1      KeyTransport = C.AWZ_KEY_TRANSPORT_RSA_PKCS1       // RSA with PKCS #1 v1.5 padding
	KeyTransportRSAOAEPSHA256 KeyTransport = C.AWZ_KEY_TRANSPORT_RSA_OAEP_SHA256 // RSAES-OAEP with SHA-256; check that each viewer supports it
)

// Recipient is one recipient of a file encrypted for certificate holders.
type Recipient struct {
	Certificate []byte      // the certificate as PEM or DER, with an RSA or EC public key; the private key is not needed
	Permissions *Permission // what this recipient may do; every permission when nil
}

// RecipientEncryption is a new AES-256 encryption for certificate holders. Each recipient opens
// the file with the private key of its certificate, for example with OpenOptions.PKCS12, and
// gets its own permissions.
type RecipientEncryption struct {
	Recipients    []Recipient  // from 1 to 1024 recipients
	KeyTransport  KeyTransport // how the file key is wrapped for RSA recipients
	PlainMetadata bool         // leave the XMP metadata unencrypted
}

// maxRecipients is the most recipients one call takes.
const maxRecipients = 1024

// Rectangle is an area in points from the bottom left of the page.
type Rectangle struct {
	Left, Bottom, Right, Top float64
}

// SignatureOptions says how to sign. Give one key: PKCS12 (in memory), PKCS12Path, or Certificate
// with PrivateKey (PEM).
type SignatureOptions struct {
	PKCS12         []byte        // a PKCS#12 file (.p12 or .pfx) in memory with the certificate and its private key
	PKCS12Path     string        // the path of a PKCS#12 file
	Password       string        // the password of the PKCS#12 file or of an encrypted PEM key
	PasswordBytes  []byte        // Password as UTF-8 bytes, in place of Password, as in OpenOptions
	Certificate    []byte        // the certificate as PEM or DER
	PrivateKey     []byte        // the private key as PEM
	Chain          []byte        // the certificates that issued the signer's certificate, as PEM
	Field          string        // the signature field; Signature1 when empty
	Reason         string        // the reason for signing
	Location       string        // where the signature was made
	ContactInfo    string        // how to reach the signer
	SignerName     string        // the signer's name; the common name of the certificate when empty
	SigningTime    string        // the signing time in ISO 8601, such as 2026-11-03T10:00:00+01:00; now when empty
	Page           int           // the zero-based page of a new field
	Rectangle      Rectangle     // a visible signature here; invisible when empty
	AppearanceText string        // the text of a visible signature, with {SignerName}, {Date}, {Reason} and {Location}
	Level          PadesLevel    // the PAdES level; the levels above PadesB need TimestampURL
	TimestampURL   string        // the address of an RFC 3161 time-stamping service
	Certification  Certification // makes the signature a certification signature
	HashAlgorithm  HashAlgorithm // the hash algorithm of a batch signature; only for SignBatch
	RSAPSS         bool          // your own signer signs with RSASSA-PSS in place of PKCS #1 v1.5; only for an RSA key and SignBatch
}

// VerifyOptions says how to check signatures.
type VerifyOptions struct {
	TrustedRoots              []byte // the root certificates to trust in place of the system's, as PEM, or one as DER
	ValidationTime            string // the time to check the certificates at, in ISO 8601
	SkipChain                 bool   // skip the check of the certificate chains
	AllowCertificateDownloads bool   // download missing issuer certificates from the addresses in the file's certificates; off by default, since the file chooses them
	RejectWeakAlgorithms      bool   // refuse signatures with weak algorithms (SHA-1, short RSA or EC keys); their integrity is then unsupported
}

// cBlocks holds the C copies of one call. Secrets are overwritten before they are freed, so no
// copy of a password or key outlives the call.
type cBlocks struct {
	blocks  []unsafe.Pointer
	lengths []int
}

func (b *cBlocks) text(value string) (*C.char, error) {
	text, err := cOptional(value)
	if err != nil || text == nil {
		return nil, err
	}
	b.blocks = append(b.blocks, unsafe.Pointer(text))
	b.lengths = append(b.lengths, len(value)+1)
	return text, nil
}

// secret copies a password into a NUL-terminated C block: text, or raw when raw is not nil. An
// empty, non-nil raw is the empty password. The block is overwritten with the others.
func (b *cBlocks) secret(text string, raw []byte, name string) (*C.char, error) {
	if raw == nil {
		return b.text(text)
	}
	if text != "" {
		return nil, invalidArgument("set " + name + " or " + name + "Bytes, not both")
	}
	if bytes.IndexByte(raw, 0) >= 0 {
		return nil, invalidArgument(name + "Bytes contains a NUL byte")
	}
	block, err := b.zeroed(uintptr(len(raw)) + 1)
	if err != nil {
		return nil, err
	}
	if len(raw) > 0 {
		C.memcpy(block, unsafe.Pointer(&raw[0]), C.size_t(len(raw)))
	}
	return (*C.char)(block), nil
}

// secrets fills the password fields of an option struct.
func (b *cBlocks) secrets(fields []secretField) error {
	for _, field := range fields {
		value, err := b.secret(field.text, field.raw, field.name)
		if err != nil {
			return err
		}
		*field.target = value
	}
	return nil
}

type secretField struct {
	name   string
	text   string
	raw    []byte
	target **C.char
}

func (b *cBlocks) bytes(value []byte) (*C.uint8_t, C.size_t) {
	if len(value) == 0 {
		return nil, 0
	}
	block := C.CBytes(value)
	b.blocks = append(b.blocks, block)
	b.lengths = append(b.lengths, len(value))
	return (*C.uint8_t)(block), C.size_t(len(value))
}

// zeroed allocates a struct in C memory with every byte zero, padding too, as the header asks.
// It lives in C memory because it holds pointers to C memory. It is overwritten and freed with
// the other blocks.
func (b *cBlocks) zeroed(size uintptr) (unsafe.Pointer, error) {
	// cgo makes C.malloc panic when it fails, but C.calloc returns NULL.
	block := C.calloc(1, C.size_t(size))
	if block == nil {
		status := C.awz_status(C.AWZ_ERROR_OUT_OF_MEMORY)
		return nil, &Error{Status: int(status), Name: C.GoString(C.awz_status_name(status)), Message: "the Go binding ran out of memory"}
	}
	b.blocks = append(b.blocks, block)
	b.lengths = append(b.lengths, int(size))
	return block, nil
}

func (b *cBlocks) free() {
	b.wipe()
	for _, block := range b.blocks {
		C.free(block)
	}
	b.blocks, b.lengths = nil, nil
}

// wipe overwrites every block with zeros. The blocks stay allocated until free.
func (b *cBlocks) wipe() {
	for i, block := range b.blocks {
		C.memset(block, 0, C.size_t(b.lengths[i]))
	}
}

// block returns the bytes of one block, for the tests.
func (b *cBlocks) block(index int) []byte {
	return unsafe.Slice((*byte)(b.blocks[index]), b.lengths[index])
}

func (b *cBlocks) texts(pairs []textField) error {
	for _, pair := range pairs {
		value, err := b.text(pair.value)
		if err != nil {
			return err
		}
		*pair.target = value
	}
	return nil
}

type textField struct {
	value  string
	target **C.char
}

func openOptions(options OpenOptions, blocks *cBlocks) (*C.awz_open_options, error) {
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_open_options{}))
	if err != nil {
		return nil, err
	}
	native := (*C.awz_open_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	if err := blocks.secrets([]secretField{
		{"Password", options.Password, options.PasswordBytes, &native.password},
		{"PKCS12Password", options.PKCS12Password, options.PKCS12PasswordBytes, &native.pkcs12_password},
	}); err != nil {
		return nil, err
	}
	native.pkcs12, native.pkcs12_length = blocks.bytes(options.PKCS12)
	if options.AllowLegacyEncryption {
		native.allow_legacy_encryption = 1
	}
	return native, nil
}

// OpenDocumentWith opens an encrypted PDF file from memory with a password or a certificate. A
// file the options do not open gives AWZ_ERROR_ENCRYPTION.
func OpenDocumentWith(pdf []byte, options OpenOptions) (*Document, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	var blocks cBlocks
	defer blocks.free()
	native, err := openOptions(options, &blocks)
	if err != nil {
		return nil, err
	}
	// The file is not a secret: copy it without the overwrite that the blocks get.
	var data *C.uint8_t
	length := C.size_t(len(pdf))
	if len(pdf) > 0 {
		copied := C.CBytes(pdf)
		defer C.free(copied)
		data = (*C.uint8_t)(copied)
	}
	d := &Document{}
	if err := call(func() C.awz_status { return C.go_document_open_with_options(data, length, native, &d.handle) }); err != nil {
		return nil, err
	}
	return d, nil
}

// OpenDocumentFileWith opens an encrypted PDF file from disk with a password or a certificate.
func OpenDocumentFileWith(path string, options OpenOptions) (*Document, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	var blocks cBlocks
	defer blocks.free()
	name, err := cString(path)
	if err != nil {
		return nil, err
	}
	defer free(name)
	native, err := openOptions(options, &blocks)
	if err != nil {
		return nil, err
	}
	d := &Document{}
	if err := call(func() C.awz_status { return C.go_document_open_file_with_options(name, native, &d.handle) }); err != nil {
		return nil, err
	}
	return d, nil
}

// Security returns the encryption and what opening the file allows, as JSON: encrypted, handler,
// algorithm, unlocked, owner_access, permissions (the Permission bits) and allowed (their names).
func (d *Document) Security() (string, error) {
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status {
		return C.go_document_security(h, json, length)
	})
}

// SaveEncrypted returns the file with a new AES-256 password encryption. The document does not
// change. An encrypted document needs the owner password to change its encryption.
func (d *Document) SaveEncrypted(options Encryption) ([]byte, error) {
	var blocks cBlocks
	defer blocks.free()
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_encryption_options{}))
	if err != nil {
		return nil, err
	}
	native := (*C.awz_encryption_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	if err := blocks.secrets([]secretField{
		{"UserPassword", options.UserPassword, options.UserPasswordBytes, &native.user_password},
		{"OwnerPassword", options.OwnerPassword, options.OwnerPasswordBytes, &native.owner_password},
	}); err != nil {
		return nil, err
	}
	if options.Permissions != nil {
		native.permissions = C.uint32_t(*options.Permissions)
		native.set = C.AWZ_ENCRYPTION_SET_PERMISSIONS
	}
	if options.PlainMetadata {
		native.plain_metadata = 1
	}
	if options.AttachmentsOnly {
		native.attachments_only = 1
	}
	var pdf *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_save_encrypted(h, native, &pdf, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(pdf, length), nil
}

// SaveEncryptedForRecipients returns the file with a new AES-256 encryption for certificate
// holders. The document does not change. An encrypted document needs the owner password to change
// its encryption.
func (d *Document) SaveEncryptedForRecipients(options RecipientEncryption) ([]byte, error) {
	count := len(options.Recipients)
	if count == 0 || count > maxRecipients {
		return nil, invalidArgument("give from 1 to 1024 recipients")
	}
	var blocks cBlocks
	defer blocks.free()
	stride := unsafe.Sizeof(C.awz_recipient{})
	array, err := blocks.zeroed(stride * uintptr(count))
	if err != nil {
		return nil, err
	}
	entries := unsafe.Slice((*C.awz_recipient)(array), count)
	for i, recipient := range options.Recipients {
		entry := &entries[i]
		entry.size = C.size_t(stride)
		if recipient.Permissions != nil {
			entry.permissions = C.uint32_t(*recipient.Permissions)
			entry.set = C.AWZ_RECIPIENT_SET_PERMISSIONS
		}
		entry.certificate, entry.certificate_length = blocks.bytes(recipient.Certificate)
	}
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_recipient_encryption_options{}))
	if err != nil {
		return nil, err
	}
	native := (*C.awz_recipient_encryption_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.recipients = (*C.awz_recipient)(array)
	native.recipient_count = C.size_t(count)
	native.key_transport = C.awz_key_transport(options.KeyTransport)
	if options.PlainMetadata {
		native.plain_metadata = 1
	}
	var pdf *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_save_encrypted_for_recipients(h, native, &pdf, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(pdf, length), nil
}

// SaveDecrypted returns the file without encryption. An encrypted document needs the owner password.
func (d *Document) SaveDecrypted() ([]byte, error) {
	var pdf *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_save_decrypted(h, &pdf, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(pdf, length), nil
}

// Sign signs the document with a PAdES signature and returns the signed file. The document does
// not change. An encrypted document is signed with the key it was opened with, and the signed
// file keeps its encryption. A user password needs the permission to fill in forms or add
// annotations.
func (d *Document) Sign(options SignatureOptions) ([]byte, error) {
	var blocks cBlocks
	defer blocks.free()
	native, err := signatureOptions(options, &blocks)
	if err != nil {
		return nil, err
	}
	var pdf *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_sign(h, native, &pdf, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(pdf, length), nil
}

// signatureOptions fills an awz_signature_options struct in C memory.
func signatureOptions(options SignatureOptions, blocks *cBlocks) (*C.awz_signature_options, error) {
	page, err := pageIndex(options.Page)
	if err != nil {
		return nil, err
	}
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_signature_options{}))
	if err != nil {
		return nil, err
	}
	native := (*C.awz_signature_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	if err := blocks.texts([]textField{
		{options.PKCS12Path, &native.pkcs12_path},
		{options.Field, &native.field},
		{options.Reason, &native.reason},
		{options.Location, &native.location},
		{options.ContactInfo, &native.contact_info},
		{options.SignerName, &native.signer_name},
		{options.SigningTime, &native.signing_time},
		{options.AppearanceText, &native.appearance_text},
		{options.TimestampURL, &native.timestamp_url},
	}); err != nil {
		return nil, err
	}
	if err := blocks.secrets([]secretField{{"Password", options.Password, options.PasswordBytes, &native.password}}); err != nil {
		return nil, err
	}
	native.pkcs12, native.pkcs12_length = blocks.bytes(options.PKCS12)
	native.certificate, native.certificate_length = blocks.bytes(options.Certificate)
	native.private_key, native.private_key_length = blocks.bytes(options.PrivateKey)
	native.chain, native.chain_length = blocks.bytes(options.Chain)
	native.page = page
	native.left = C.double(options.Rectangle.Left)
	native.bottom = C.double(options.Rectangle.Bottom)
	native.right = C.double(options.Rectangle.Right)
	native.top = C.double(options.Rectangle.Top)
	native.level = C.awz_pades_level(options.Level)
	native.certification = C.awz_certification(options.Certification)
	return native, nil
}

// BatchSigner is your own signer for SignBatch: a smart card, an HSM or a remote signing service.
// It gets the hash of every file at once and returns one signature value per hash, in the same
// order: PKCS #1 v1.5 (or RSASSA-PSS with SignatureOptions.RSAPSS) for an RSA key, a DER-encoded
// ECDSA value for an EC key. Sign each hash as it is, without hashing it again.
type BatchSigner func(hashes [][]byte) ([][]byte, error)

// SignBatch signs many files with one call of your own signer and returns the signed files, in
// order: batch signing. A smart card or HSM asks for its PIN once, and a remote signing service
// asks for one approval. Set the signer's certificate in options.Certificate, without a private
// key; the other options apply to every file. Batch signing needs a licence that enables signature
// workflows; without it, SignBatch returns AWZ_ERROR_LICENSE before any file is read or the
// signer runs. When one file cannot be signed, the signer does not run for any file.
func SignBatch(pdfs [][]byte, signer BatchSigner, options SignatureOptions) ([][]byte, error) {
	if signer == nil {
		return nil, invalidArgument("the signer is nil")
	}
	var blocks cBlocks
	defer blocks.free()
	native, err := signatureOptions(options, &blocks)
	if err != nil {
		return nil, err
	}
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_external_signer{}))
	if err != nil {
		return nil, err
	}
	external := (*C.awz_external_signer)(block)
	external.size = C.size_t(unsafe.Sizeof(*external))
	external.hash_algorithm = C.awz_hash_algorithm(options.HashAlgorithm)
	if options.RSAPSS {
		external.rsa_pss = 1
	}
	var batch C.uintptr_t
	if err := call(func() C.awz_status { return C.go_signing_batch_new(native, external, &batch) }); err != nil {
		return nil, err
	}
	defer C.go_signing_batch_free(batch)
	for _, pdf := range pdfs {
		if err := withBytes(pdf, func(data *C.uint8_t, length C.size_t) error {
			return call(func() C.awz_status { return C.go_signing_batch_add(batch, data, length) })
		}); err != nil {
			return nil, err
		}
	}
	var count C.size_t
	if err := call(func() C.awz_status { return C.go_signing_batch_prepare(batch, &count) }); err != nil {
		return nil, err
	}
	hashes := make([][]byte, 0, int(count))
	for index := C.size_t(0); index < count; index++ {
		var hash *C.uint8_t
		var length C.size_t
		if err := call(func() C.awz_status { return C.go_signing_batch_hash(batch, index, &hash, &length) }); err != nil {
			return nil, err
		}
		hashes = append(hashes, takeBytes(hash, length))
	}
	values, err := signer(hashes)
	if err != nil {
		return nil, err
	}
	if len(values) != len(hashes) {
		return nil, invalidArgument(fmt.Sprintf("the signer returned %d signature values for %d hashes", len(values), len(hashes)))
	}
	for index, value := range values {
		if err := withBytes(value, func(data *C.uint8_t, length C.size_t) error {
			return call(func() C.awz_status { return C.go_signing_batch_set_signature(batch, C.size_t(index), data, length) })
		}); err != nil {
			return nil, err
		}
	}
	if err := call(func() C.awz_status { return C.go_signing_batch_finish(batch) }); err != nil {
		return nil, err
	}
	signed := make([][]byte, 0, int(count))
	for index := C.size_t(0); index < count; index++ {
		var pdf *C.uint8_t
		var length C.size_t
		if err := call(func() C.awz_status { return C.go_signing_batch_result(batch, index, &pdf, &length) }); err != nil {
			return nil, err
		}
		signed = append(signed, takeBytes(pdf, length))
	}
	return signed, nil
}

// withBytes copies bytes into C memory for one call and frees them after it. No bytes give a
// pointer to one zero byte, so the call sees an empty block, not NULL.
func withBytes(value []byte, use func(data *C.uint8_t, length C.size_t) error) error {
	copied := make([]byte, len(value)+1)
	copy(copied, value)
	block := C.CBytes(copied)
	defer C.free(block)
	return use((*C.uint8_t)(block), C.size_t(len(value)))
}

// Signatures checks every signature and returns the report as JSON: {"all_valid":true,"signatures":[...]}.
// An encrypted document is checked with the key it was opened with.
func (d *Document) Signatures(options VerifyOptions) (string, error) {
	var blocks cBlocks
	defer blocks.free()
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_verify_options{}))
	if err != nil {
		return "", err
	}
	native := (*C.awz_verify_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	if err := blocks.texts([]textField{{options.ValidationTime, &native.validation_time}}); err != nil {
		return "", err
	}
	native.trusted_roots, native.trusted_roots_length = blocks.bytes(options.TrustedRoots)
	if options.SkipChain {
		native.skip_chain = 1
	}
	if options.AllowCertificateDownloads {
		native.allow_certificate_downloads = 1
	}
	if options.RejectWeakAlgorithms {
		native.reject_weak_algorithms = 1
	}
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status {
		return C.go_document_signatures(h, native, json, length)
	})
}
