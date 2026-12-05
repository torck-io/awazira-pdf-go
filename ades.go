package awazirapdf

/*
#include <stdlib.h>
#include <string.h>
#include "awazira_pdf.h"

// The XAdES and CAdES calls, with the signing handle as uintptr_t (see awazirapdf.go).
static awz_status go_ades_signing_new(awz_ades_format format, const uint8_t *data, size_t length, const awz_signature_options *options, const awz_ades_options *ades, const awz_external_signer *signer, uintptr_t *out) { return awz_ades_signing_new(format, data, length, options, ades, signer, (awz_ades_signing **)out); }
static awz_status go_ades_signing_hash(uintptr_t s, uint8_t **hash, size_t *length) { return awz_ades_signing_hash((awz_ades_signing *)s, hash, length); }
static awz_status go_ades_signing_finish(uintptr_t s, const uint8_t *value, size_t length, uint8_t **out, size_t *out_length) { return awz_ades_signing_finish((awz_ades_signing *)s, value, length, out, out_length); }
static void go_ades_signing_free(uintptr_t s) { awz_ades_signing_free((awz_ades_signing *)s); }
*/
import "C"

import (
	"fmt"
	"math"
	"strings"
	"unsafe"
)

// XadesProfile says where an XML signature goes and which signed properties it carries
// (awazira/pdf#1759).
type XadesProfile int

// The profiles. XadesGeneric, the zero value, is an enveloped signature with the signed properties
// of XAdES B-B.
const (
	XadesGeneric   XadesProfile = C.AWZ_XADES_GENERIC   // an enveloped signature as the last child of the root element
	XadesUBL       XadesProfile = C.AWZ_XADES_UBL       // a UBL 2.1 invoice or credit note: the signature goes into a UBL extension
	XadesFacturae  XadesProfile = C.AWZ_XADES_FACTURAE  // a Spanish Facturae invoice: XAdES-EPES with the policy 3.1 and the role emisor
	XadesFatturaPA XadesProfile = C.AWZ_XADES_FATTURAPA // an Italian FatturaPA invoice: XAdES-BES
)

// AdesOptions holds the settings of an XAdES or CAdES signature that SignatureOptions does not
// carry. Of SignatureOptions, only the key, the chain, the signing time, the level, the
// time-stamping address and, for your own signer, the hash algorithm and RSAPSS apply.
type AdesOptions struct {
	Profile     XadesProfile // where an XML signature goes; only for XML signatures
	ClaimedRole string       // the role the signer claims, such as emisor, receptor or tercero for Facturae; only for XML signatures
	SignatureID string       // the Id of the ds:Signature element; derived from the document when empty. Only for XML signatures
	Detached    bool         // leaves the content outside a CMS signature (a .p7s file); only for CMS signatures
	// Policy names a signature policy, which makes an XML signature XAdES-EPES; when nil, the
	// profile decides: XadesFacturae names the Facturae 3.1 policy, the others none.
	Policy *SignaturePolicy
}

// SignaturePolicy is a signature policy that an XAdES-EPES signature names.
type SignaturePolicy struct {
	Identifier      string // the policy identifier, a URI or urn:oid: value
	DigestAlgorithm string // the hash algorithm of Digest: SHA1, SHA256, SHA384 or SHA512
	Digest          []byte // the hash of the policy document
	Description     string // a description written next to the identifier; none when empty
}

// TrustAnchor is a root or issuing CA (PEM or DER) that issues qualified certificates in a
// jurisdiction, such as ES, IT or EU.
type TrustAnchor struct {
	Certificate         []byte
	Jurisdiction        string
	TrustOnly           bool   // an anchor for trust only: it issues no qualified certificates
	RequiresQcStatement bool   // a certificate counts as qualified only with the EU qualified-certificate statement
	Name                string // the name of the trust service or CA, for the report
	ServiceType         string // the service type URI of ETSI TS 119 612: CA/QC counts only for signers, TSA/QTST only for time-stamps
}

// TrustedList is a trusted list of ETSI TS 119 612. Without SigningCertificates, the signature of
// the list is not checked: use that only for a list from a source you trust.
type TrustedList struct {
	XML                 []byte
	SigningCertificates []byte
}

// AdesVerifyOptions says how to check XAdES and CAdES signatures. With roots, anchors or lists,
// only they are trusted; without them, the system's roots are.
type AdesVerifyOptions struct {
	TrustedRoots                []byte        // roots to trust without a jurisdiction, as PEM, or one as DER
	TrustAnchors                []TrustAnchor // anchors with their jurisdiction; each signature lists its qualifications
	TrustedLists                []TrustedList // trusted lists whose services are anchors in the list's territory
	ValidationTime              string        // the time to check the certificates at, in ISO 8601
	SkipChain                   bool          // skip the check of the certificate chains
	AllowCertificateDownloads   bool          // download missing issuer certificates; off by default, since the file chooses the addresses
	RejectWeakAlgorithms        bool          // refuse signatures with weak algorithms; their integrity is then unsupported
	RequireQualifiedCertificate bool          // require the EU qualified-certificate statement in the signer's certificate
	DetachedContent             []byte        // the content of a detached CMS signature (a .p7s file)
	RequiredCertificatePolicies []string      // OIDs the signer's certificate must name at least one of
	ExtraCertificates           []byte        // certificates to build chains with, not trusted, as PEM or one DER certificate
	// KnownPolicies are the policies whose hash is checked; when not nil, they replace the
	// default, the Facturae 3.1 policy. An empty, non-nil slice is refused.
	KnownPolicies []SignaturePolicy
	MaxSignatures int // the most signatures checked, up to 1024; 16 when 0
}

// HashSigner is your own signer for an XAdES or CAdES signature: it gets the hash and returns the
// signature value, PKCS #1 v1.5 (or RSASSA-PSS with SignatureOptions.RSAPSS) for an RSA key or a
// DER-encoded ECDSA value for an EC key. Sign the hash as it is, without hashing it again.
type HashSigner func(hash []byte) ([]byte, error)

func adesOptions(options AdesOptions, blocks *cBlocks) (*C.awz_ades_options, error) {
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_ades_options{}))
	if err != nil {
		return nil, err
	}
	native := (*C.awz_ades_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.profile = C.awz_xades_profile(options.Profile)
	if options.Detached {
		native.detached = 1
	}
	if err := blocks.texts([]textField{{options.ClaimedRole, &native.claimed_role}, {options.SignatureID, &native.signature_id}}); err != nil {
		return nil, err
	}
	if options.Policy != nil {
		policy, err := signaturePolicies([]SignaturePolicy{*options.Policy}, blocks)
		if err != nil {
			return nil, err
		}
		native.policy = policy
	}
	return native, nil
}

// signaturePolicies copies policies into a C array of awz_signature_policy; an empty slice still
// gets one zeroed entry, so the pointer is not NULL.
func signaturePolicies(policies []SignaturePolicy, blocks *cBlocks) (*C.awz_signature_policy, error) {
	n := len(policies)
	array, err := blocks.zeroed(uintptr(max(n, 1)) * unsafe.Sizeof(C.awz_signature_policy{}))
	if err != nil {
		return nil, err
	}
	entries := unsafe.Slice((*C.awz_signature_policy)(array), max(n, 1))
	for i, policy := range policies {
		entries[i].size = C.size_t(unsafe.Sizeof(entries[i]))
		entries[i].digest, entries[i].digest_length = blocks.bytes(policy.Digest)
		if err := blocks.texts([]textField{
			{policy.Identifier, &entries[i].identifier},
			{policy.DigestAlgorithm, &entries[i].digest_algorithm},
			{policy.Description, &entries[i].description},
		}); err != nil {
			return nil, err
		}
	}
	return (*C.awz_signature_policy)(array), nil
}

// SignXML signs an XML document, such as a UBL, Facturae or FatturaPA invoice, with XAdES and
// returns it. Give the key in key as for Document.Sign. Signing needs a licence with e-invoicing.
// With an RSA key and a fixed signing time, the same call gives the same bytes.
func SignXML(xml []byte, key SignatureOptions, options AdesOptions) ([]byte, error) {
	return adesSign(C.AWZ_ADES_XADES, xml, key, options)
}

// SignP7m signs content, such as a FatturaPA invoice, with CAdES and returns the .p7m file (or a
// detached .p7s file with options.Detached). The level is PadesB or PadesT.
func SignP7m(content []byte, key SignatureOptions, options AdesOptions) ([]byte, error) {
	return adesSign(C.AWZ_ADES_CADES, content, key, options)
}

// SignXMLWith signs an XML document with XAdES with your own signer. Set the signer's certificate
// in certificate.Certificate, without a private key. Your own signer needs a licence with signature
// workflows too.
func SignXMLWith(xml []byte, signer HashSigner, certificate SignatureOptions, options AdesOptions) ([]byte, error) {
	return adesSignWith(C.AWZ_ADES_XADES, xml, signer, certificate, options)
}

// SignP7mWith signs content with CAdES with your own signer, as SignXMLWith.
func SignP7mWith(content []byte, signer HashSigner, certificate SignatureOptions, options AdesOptions) ([]byte, error) {
	return adesSignWith(C.AWZ_ADES_CADES, content, signer, certificate, options)
}

func adesSign(format C.awz_ades_format, data []byte, key SignatureOptions, options AdesOptions) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	var blocks cBlocks
	defer blocks.free()
	native, err := signatureOptions(key, &blocks)
	if err != nil {
		return nil, err
	}
	ades, err := adesOptions(options, &blocks)
	if err != nil {
		return nil, err
	}
	var out *C.uint8_t
	var length C.size_t
	if err := withBytes(data, func(bytes *C.uint8_t, size C.size_t) error {
		return call(func() C.awz_status {
			if format == C.AWZ_ADES_CADES {
				return C.awz_p7m_sign(bytes, size, native, ades, &out, &length)
			}
			return C.awz_xml_sign(bytes, size, native, ades, &out, &length)
		})
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

func adesSignWith(format C.awz_ades_format, data []byte, signer HashSigner, certificate SignatureOptions, options AdesOptions) ([]byte, error) {
	if signer == nil {
		return nil, invalidArgument("the signer is nil")
	}
	if err := checkAbi(); err != nil {
		return nil, err
	}
	var blocks cBlocks
	defer blocks.free()
	native, err := signatureOptions(certificate, &blocks)
	if err != nil {
		return nil, err
	}
	ades, err := adesOptions(options, &blocks)
	if err != nil {
		return nil, err
	}
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_external_signer{}))
	if err != nil {
		return nil, err
	}
	external := (*C.awz_external_signer)(block)
	external.size = C.size_t(unsafe.Sizeof(*external))
	external.hash_algorithm = C.awz_hash_algorithm(certificate.HashAlgorithm)
	if certificate.RSAPSS {
		external.rsa_pss = 1
	}
	var signing C.uintptr_t
	if err := withBytes(data, func(bytes *C.uint8_t, size C.size_t) error {
		return call(func() C.awz_status { return C.go_ades_signing_new(format, bytes, size, native, ades, external, &signing) })
	}); err != nil {
		return nil, err
	}
	defer C.go_ades_signing_free(signing)
	var hash *C.uint8_t
	var hashLength C.size_t
	if err := call(func() C.awz_status { return C.go_ades_signing_hash(signing, &hash, &hashLength) }); err != nil {
		return nil, err
	}
	value, err := signer(takeBytes(hash, hashLength))
	if err != nil {
		return nil, err
	}
	var out *C.uint8_t
	var length C.size_t
	if err := withBytes(value, func(bytes *C.uint8_t, size C.size_t) error {
		return call(func() C.awz_status { return C.go_ades_signing_finish(signing, bytes, size, &out, &length) })
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// XMLSignatures checks every XML signature of a document and returns the report as JSON:
// {"all_valid":true,"signatures":[...]}. Each signature lists its qualifications per jurisdiction
// of the trust anchors. Checking is free.
func XMLSignatures(xml []byte, options AdesVerifyOptions) (string, error) {
	return adesSignatures(C.AWZ_ADES_XADES, xml, options)
}

// P7mSignatures checks a CAdES signature, such as a signed FatturaPA .p7m file, and returns the
// report as JSON, with the signed content in base64.
func P7mSignatures(p7m []byte, options AdesVerifyOptions) (string, error) {
	return adesSignatures(C.AWZ_ADES_CADES, p7m, options)
}

func adesSignatures(format C.awz_ades_format, data []byte, options AdesVerifyOptions) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	if len(options.TrustAnchors) > 1024 || len(options.TrustedLists) > 64 {
		return "", invalidArgument(fmt.Sprintf("%d trust anchors and %d trusted lists: the most are 1024 and 64", len(options.TrustAnchors), len(options.TrustedLists)))
	}
	var blocks cBlocks
	defer blocks.free()
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_ades_verify_options{}))
	if err != nil {
		return "", err
	}
	native := (*C.awz_ades_verify_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	if err := blocks.texts([]textField{{options.ValidationTime, &native.validation_time}}); err != nil {
		return "", err
	}
	native.trusted_roots, native.trusted_roots_length = blocks.bytes(options.TrustedRoots)
	native.detached_content, native.detached_content_length = blocks.bytes(options.DetachedContent)
	if n := len(options.TrustAnchors); n > 0 {
		array, err := blocks.zeroed(uintptr(n) * unsafe.Sizeof(C.awz_trust_anchor{}))
		if err != nil {
			return "", err
		}
		entries := unsafe.Slice((*C.awz_trust_anchor)(array), n)
		for i, anchor := range options.TrustAnchors {
			entries[i].size = C.size_t(unsafe.Sizeof(entries[i]))
			entries[i].certificate, entries[i].certificate_length = blocks.bytes(anchor.Certificate)
			if err := blocks.texts([]textField{
				{anchor.Jurisdiction, &entries[i].jurisdiction},
				{anchor.Name, &entries[i].name},
				{anchor.ServiceType, &entries[i].service_type},
			}); err != nil {
				return "", err
			}
			if anchor.TrustOnly {
				entries[i].trust_only = 1
			}
			if anchor.RequiresQcStatement {
				entries[i].requires_qc_statement = 1
			}
		}
		native.trust_anchors = (*C.awz_trust_anchor)(array)
		native.trust_anchor_count = C.size_t(n)
	}
	if n := len(options.TrustedLists); n > 0 {
		array, err := blocks.zeroed(uintptr(n) * unsafe.Sizeof(C.awz_trusted_list{}))
		if err != nil {
			return "", err
		}
		entries := unsafe.Slice((*C.awz_trusted_list)(array), n)
		for i, list := range options.TrustedLists {
			entries[i].size = C.size_t(unsafe.Sizeof(entries[i]))
			entries[i].xml, entries[i].xml_length = blocks.bytes(list.XML)
			entries[i].signing_certificates, entries[i].signing_certificates_length = blocks.bytes(list.SigningCertificates)
		}
		native.trusted_lists = (*C.awz_trusted_list)(array)
		native.trusted_list_count = C.size_t(n)
	}
	if options.SkipChain {
		native.skip_chain = 1
	}
	if options.AllowCertificateDownloads {
		native.allow_certificate_downloads = 1
	}
	if options.RejectWeakAlgorithms {
		native.reject_weak_algorithms = 1
	}
	if options.RequireQualifiedCertificate {
		native.require_qualified_certificate = 1
	}
	if err := blocks.texts([]textField{{strings.Join(options.RequiredCertificatePolicies, " "), &native.required_certificate_policies}}); err != nil {
		return "", err
	}
	native.extra_certificates, native.extra_certificates_length = blocks.bytes(options.ExtraCertificates)
	if options.KnownPolicies != nil {
		policies, err := signaturePolicies(options.KnownPolicies, &blocks)
		if err != nil {
			return "", err
		}
		native.known_policies = policies
		native.known_policy_count = C.size_t(len(options.KnownPolicies))
	}
	if options.MaxSignatures < 0 || options.MaxSignatures > math.MaxInt32 {
		return "", invalidArgument(fmt.Sprintf("MaxSignatures %d is out of range", options.MaxSignatures))
	}
	native.max_signatures = C.int32_t(options.MaxSignatures)
	var json *C.char
	var length C.size_t
	if err := withBytes(data, func(bytes *C.uint8_t, size C.size_t) error {
		return call(func() C.awz_status {
			if format == C.AWZ_ADES_CADES {
				return C.awz_p7m_signatures(bytes, size, native, &json, &length)
			}
			return C.awz_xml_signatures(bytes, size, native, &json, &length)
		})
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}
