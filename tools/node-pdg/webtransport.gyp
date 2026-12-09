# Source lists for the pins in prepare-webtransport.js. Builds only with node-gyp.
{
  "target_defaults": {
    "cflags": [
      "-fPIC"
    ],
    "cflags_c": [
      "-std=gnu11"
    ],
    "xcode_settings": {
      "GCC_C_LANGUAGE_STANDARD": "gnu11"
    },
    "conditions": [
      [
        "OS==\"win\"",
        {
          "defines": [
            "_WINDOWS",
            "_CRT_SECURE_NO_WARNINGS",
            # Picotls async signing exposes an int fd, not a Windows HANDLE.
            # PDG uses synchronous signing; keep that unused path out of this build.
            "OPENSSL_NO_ASYNC",
            "NOMINMAX"
          ],
          "include_dirs": [
            "webtransport-deps/picotls/picotlsvs/picotls"
          ],
          "libraries": [
            "-lws2_32.lib",
            "-lcrypt32.lib",
            "-lbcrypt.lib"
          ]
        }
      ]
    ]
  },
  "targets": [
    {
      "target_name": "picohttp_core",
      "sources": [
        "webtransport-deps/picoquic/picohttp/democlient.c",
        "webtransport-deps/picoquic/picohttp/demoserver.c",
        "webtransport-deps/picoquic/picohttp/h3zero.c",
        "webtransport-deps/picoquic/picohttp/h3zero_client.c",
        "webtransport-deps/picoquic/picohttp/h3zero_common.c",
        "webtransport-deps/picoquic/picohttp/h3zero_server.c",
        "webtransport-deps/picoquic/picohttp/h3zero_uri.c",
        "webtransport-deps/picoquic/picohttp/h3zero_url_template.c",
        "webtransport-deps/picoquic/picohttp/picomask.c",
        "webtransport-deps/picoquic/picohttp/picoquic_ns.c",
        "webtransport-deps/picoquic/picohttp/quicperf.c",
        "webtransport-deps/picoquic/picohttp/webtransport.c"
      ],
      "include_dirs": [
        "webtransport-deps/picotls/include",
        "webtransport-deps/mbedtls/include",
        "webtransport-deps/picoquic/picoquic",
        "webtransport-deps/picoquic/picohttp",
        "webtransport-deps/mbedtls/3rdparty/everest/include",
        "webtransport-deps/mbedtls/3rdparty/p256-m",
        "webtransport-deps/mbedtls/3rdparty/p256-m/p256-m",
        "webtransport-deps/picoquic/c4/src",
        "webtransport-deps/picoquic/picoquic_mbedtls",
        "webtransport-deps/picoquic/loglib"
      ],
      "defines": [
        "DISABLE_DEBUG_PRINTF",
        "PICOQUIC_WITH_MBEDTLS",
        "PTLS_WITHOUT_FUSION",
        "PTLS_WITHOUT_OPENSSL"
      ],
      "cflags": [
        "-Wno-unused-variable",
        "-Wno-unused-but-set-variable"
      ],
      "xcode_settings": {
        "OTHER_CFLAGS": [
          "-Wno-unused-variable",
          "-Wno-unused-but-set-variable"
        ]
      },
      "type": "static_library",
      "conditions": [
        # Pinned Picoquic sources retain unsigned limit checks.
        ["OS==\"linux\" and clang==0", {"cflags": ["-Wno-type-limits"]}],
        [
          "pdg_webtransport_crypto==\"openssl\"",
          {
            "defines!": [
              "PICOQUIC_WITH_MBEDTLS",
              "PTLS_WITHOUT_OPENSSL"
            ]
          }
        ]
      ]
    },
    {
      "target_name": "picoquic_log",
      "sources": [
        "webtransport-deps/picoquic/loglib/autoqlog.c",
        "webtransport-deps/picoquic/loglib/cidset.c",
        "webtransport-deps/picoquic/loglib/csv.c",
        "webtransport-deps/picoquic/loglib/logconvert.c",
        "webtransport-deps/picoquic/loglib/logreader.c",
        "webtransport-deps/picoquic/loglib/memory_log.c",
        "webtransport-deps/picoquic/loglib/qlog.c",
        "webtransport-deps/picoquic/loglib/qlog_fns.c",
        "webtransport-deps/picoquic/loglib/qlog_frames.c",
        "webtransport-deps/picoquic/loglib/svg.c"
      ],
      "include_dirs": [
        "webtransport-deps/picotls/include",
        "webtransport-deps/picoquic/picoquic",
        "webtransport-deps/picoquic/loglib",
        "webtransport-deps/mbedtls/include",
        "webtransport-deps/picoquic/c4/src",
        "webtransport-deps/picoquic/picoquic_mbedtls"
      ],
      "defines": [
        "DISABLE_DEBUG_PRINTF",
        "PICOQUIC_WITH_MBEDTLS",
        "PTLS_WITHOUT_FUSION",
        "PTLS_WITHOUT_OPENSSL"
      ],
      "cflags": [
        "-Wno-unused-variable",
        "-Wno-unused-but-set-variable"
      ],
      "xcode_settings": {
        "OTHER_CFLAGS": [
          "-Wno-unused-variable",
          "-Wno-unused-but-set-variable"
        ]
      },
      "type": "static_library",
      "conditions": [
        # Pinned Picoquic sources retain unsigned limit checks.
        ["OS==\"linux\" and clang==0", {"cflags": ["-Wno-type-limits"]}],
        [
          "pdg_webtransport_crypto==\"openssl\"",
          {
            "defines!": [
              "PICOQUIC_WITH_MBEDTLS",
              "PTLS_WITHOUT_OPENSSL"
            ]
          }
        ]
      ]
    },
    {
      "target_name": "picoquic_core",
      "sources": [
        "webtransport-deps/ptls_mbedtls_sign.c",
        "webtransport-deps/picoquic/picoquic/bbr.c",
        "webtransport-deps/picoquic/picoquic/bbr1.c",
        "webtransport-deps/picoquic/picoquic/bytestream.c",
        "webtransport-deps/picoquic/picoquic/c4.c",
        "webtransport-deps/picoquic/picoquic/cc_common.c",
        "webtransport-deps/picoquic/picoquic/config.c",
        "webtransport-deps/picoquic/picoquic/cubic.c",
        "webtransport-deps/picoquic/picoquic/dualq_aqm.c",
        "webtransport-deps/picoquic/picoquic/ech.c",
        "webtransport-deps/picoquic/picoquic/error_names.c",
        "webtransport-deps/picoquic/picoquic/fastcc.c",
        "webtransport-deps/picoquic/picoquic/frame_names.c",
        "webtransport-deps/picoquic/picoquic/frames.c",
        "webtransport-deps/picoquic/picoquic/intformat.c",
        "webtransport-deps/picoquic/picoquic/logger.c",
        "webtransport-deps/picoquic/picoquic/logwriter.c",
        "webtransport-deps/picoquic/picoquic/loss_recovery.c",
        "webtransport-deps/picoquic/picoquic/newreno.c",
        "webtransport-deps/picoquic/picoquic/pacing.c",
        "webtransport-deps/picoquic/picoquic/packet.c",
        "webtransport-deps/picoquic/picoquic/packet_names.c",
        "webtransport-deps/picoquic/picoquic/paths.c",
        "webtransport-deps/picoquic/picoquic/performance_log.c",
        "webtransport-deps/picoquic/picoquic/picohash.c",
        "webtransport-deps/picoquic/picoquic/picoquic_lb.c",
        "webtransport-deps/picoquic/picoquic/picoquic_mbedtls.c",
        "webtransport-deps/picoquic/picoquic/picoquic_ptls_fusion.c",
        "webtransport-deps/picoquic/picoquic/picoquic_ptls_minicrypto.c",
        "webtransport-deps/picoquic/picoquic/picoquic_ptls_openssl.c",
        "webtransport-deps/picoquic/picoquic/picosocks.c",
        "webtransport-deps/picoquic/picoquic/picosplay.c",
        "webtransport-deps/picoquic/picoquic/port_blocking.c",
        "webtransport-deps/picoquic/picoquic/prague.c",
        "webtransport-deps/picoquic/picoquic/qmux.c",
        "webtransport-deps/picoquic/picoquic/quicctx.c",
        "webtransport-deps/picoquic/picoquic/register_all_cc_algorithms.c",
        "webtransport-deps/picoquic/picoquic/sacks.c",
        "webtransport-deps/picoquic/picoquic/scone.c",
        "webtransport-deps/picoquic/picoquic/sender.c",
        "webtransport-deps/picoquic/picoquic/sim_link.c",
        "webtransport-deps/picoquic/picoquic/siphash.c",
        "webtransport-deps/picoquic/picoquic/sockloop.c",
        "webtransport-deps/picoquic/picoquic/spinbit.c",
        "webtransport-deps/picoquic/picoquic/streams.c",
        "webtransport-deps/picoquic/picoquic/ticket_store.c",
        "webtransport-deps/picoquic/picoquic/timing.c",
        "webtransport-deps/picoquic/picoquic/tls_api.c",
        "webtransport-deps/picoquic/picoquic/token_store.c",
        "webtransport-deps/picoquic/picoquic/tp_names.c",
        "webtransport-deps/picoquic/picoquic/transport.c",
        "webtransport-deps/picoquic/picoquic/unified_log.c",
        "webtransport-deps/picoquic/picoquic/util.c",
        "webtransport-deps/picoquic/picoquic_mbedtls/ptls_mbedtls.c"
      ],
      "include_dirs": [
        "webtransport-deps/picotls/include",
        "webtransport-deps/mbedtls/include",
        "webtransport-deps/picoquic/picoquic",
        "webtransport-deps/picoquic/c4/src",
        "webtransport-deps/picoquic/picoquic_mbedtls",
        "webtransport-deps/mbedtls/3rdparty/everest/include",
        "webtransport-deps/mbedtls/3rdparty/p256-m",
        "webtransport-deps/mbedtls/3rdparty/p256-m/p256-m"
      ],
      "defines": [
        "DISABLE_DEBUG_PRINTF",
        "PICOQUIC_WITH_MBEDTLS",
        "PTLS_WITHOUT_FUSION",
        "PTLS_WITHOUT_OPENSSL"
      ],
      "cflags": [
        "-Wno-unused-variable",
        "-Wno-unused-but-set-variable"
      ],
      "xcode_settings": {
        "OTHER_CFLAGS": [
          "-Wno-unused-variable",
          "-Wno-unused-but-set-variable"
        ]
      },
      "type": "static_library",
      "conditions": [
        # The pinned upstream sources use the ANSI Winsock entry point.
        ["OS==\"win\"", {"defines": ["_WINSOCK_DEPRECATED_NO_WARNINGS"]}],
        # Scope upstream signed-size and fallthrough diagnostics to Picoquic.
        ["OS==\"linux\" and clang==0", {"cflags": ["-Wno-type-limits", "-Wno-sign-compare", "-Wno-implicit-fallthrough"]}],
        [
          "pdg_webtransport_crypto==\"openssl\"",
          {
            "defines!": [
              "PICOQUIC_WITH_MBEDTLS",
              "PTLS_WITHOUT_OPENSSL"
            ],
            "sources!": [
              "webtransport-deps/ptls_mbedtls_sign.c",
              "webtransport-deps/picoquic/picoquic_mbedtls/ptls_mbedtls.c"
            ]
          }
        ]
      ]
    },
    {
      "target_name": "picotls_minicrypto",
      # The pinned upstream code uses partial initializers and mixed signed
      # sizes. Scope these diagnostics to Picotls, including macOS node-gyp.
      "cflags": [
        "-Wno-sign-compare",
        "-Wno-missing-field-initializers"
      ],
      "xcode_settings": {
        "OTHER_CFLAGS": [
          "-Wno-sign-compare",
          "-Wno-missing-field-initializers"
        ]
      },
      "sources": [
        "webtransport-deps/picotls/deps/cifra/src/aes.c",
        "webtransport-deps/picotls/deps/cifra/src/blockwise.c",
        "webtransport-deps/picotls/deps/cifra/src/chacha20.c",
        "webtransport-deps/picotls/deps/cifra/src/chash.c",
        "webtransport-deps/picotls/deps/cifra/src/curve25519.c",
        "webtransport-deps/picotls/deps/cifra/src/drbg.c",
        "webtransport-deps/picotls/deps/cifra/src/gcm.c",
        "webtransport-deps/picotls/deps/cifra/src/gf128.c",
        "webtransport-deps/picotls/deps/cifra/src/hmac.c",
        "webtransport-deps/picotls/deps/cifra/src/modes.c",
        "webtransport-deps/picotls/deps/cifra/src/poly1305.c",
        "webtransport-deps/picotls/deps/cifra/src/sha256.c",
        "webtransport-deps/picotls/deps/cifra/src/sha512.c",
        "webtransport-deps/picotls/deps/micro-ecc/uECC.c",
        "webtransport-deps/picotls/lib/asn1.c",
        "webtransport-deps/picotls/lib/cifra.c",
        "webtransport-deps/picotls/lib/cifra/aes128.c",
        "webtransport-deps/picotls/lib/cifra/aes256.c",
        "webtransport-deps/picotls/lib/cifra/chacha20.c",
        "webtransport-deps/picotls/lib/cifra/random.c",
        "webtransport-deps/picotls/lib/cifra/x25519.c",
        "webtransport-deps/picotls/lib/ffx.c",
        "webtransport-deps/picotls/lib/minicrypto-pem.c",
        "webtransport-deps/picotls/lib/uecc.c"
      ],
      "include_dirs": [
        "webtransport-deps/picotls/include",
        "webtransport-deps/picotls/deps/cifra/src/ext",
        "webtransport-deps/picotls/deps/cifra/src",
        "webtransport-deps/picotls/deps/micro-ecc"
      ],
      "defines": [],
      "conditions": [
        [
          "OS==\"win\"",
          {
            "defines": [
              "PTLS_WITHOUT_FUSION",
              "PTLS_WITHOUT_OPENSSL"
            ]
          }
        ]
      ],
      "type": "static_library"
    },
    {
      "target_name": "picotls_core",
      # The pinned upstream code uses partial initializers and mixed signed
      # sizes. Scope these diagnostics to Picotls, including macOS node-gyp.
      "cflags": [
        "-Wno-sign-compare",
        "-Wno-missing-field-initializers"
      ],
      "xcode_settings": {
        "OTHER_CFLAGS": [
          "-Wno-sign-compare",
          "-Wno-missing-field-initializers"
        ]
      },
      "sources": [
        "webtransport-deps/picotls/lib/hpke.c",
        "webtransport-deps/picotls/lib/pembase64.c",
        "webtransport-deps/picotls/lib/picotls.c"
      ],
      "include_dirs": [
        "webtransport-deps/picotls/include",
        "webtransport-deps/picotls/deps/cifra/src/ext",
        "webtransport-deps/picotls/deps/cifra/src",
        "webtransport-deps/picotls/deps/micro-ecc"
      ],
      "defines": [],
      "conditions": [
        [
          "OS==\"win\"",
          {
            "defines": [
              "PTLS_WITHOUT_FUSION",
              "PTLS_WITHOUT_OPENSSL"
            ],
            "sources": [
              "webtransport-deps/picotls/picotlsvs/picotls/wintimeofday.c"
            ]
          }
        ]
      ],
      "type": "static_library"
    },
    {
      "target_name": "mbedtls",
      "sources": [
        "webtransport-deps/mbedtls/library/debug.c",
        "webtransport-deps/mbedtls/library/mps_reader.c",
        "webtransport-deps/mbedtls/library/mps_trace.c",
        "webtransport-deps/mbedtls/library/net_sockets.c",
        "webtransport-deps/mbedtls/library/ssl_cache.c",
        "webtransport-deps/mbedtls/library/ssl_ciphersuites.c",
        "webtransport-deps/mbedtls/library/ssl_client.c",
        "webtransport-deps/mbedtls/library/ssl_cookie.c",
        "webtransport-deps/mbedtls/library/ssl_debug_helpers_generated.c",
        "webtransport-deps/mbedtls/library/ssl_msg.c",
        "webtransport-deps/mbedtls/library/ssl_ticket.c",
        "webtransport-deps/mbedtls/library/ssl_tls.c",
        "webtransport-deps/mbedtls/library/ssl_tls12_client.c",
        "webtransport-deps/mbedtls/library/ssl_tls12_server.c",
        "webtransport-deps/mbedtls/library/ssl_tls13_client.c",
        "webtransport-deps/mbedtls/library/ssl_tls13_generic.c",
        "webtransport-deps/mbedtls/library/ssl_tls13_keys.c",
        "webtransport-deps/mbedtls/library/ssl_tls13_server.c"
      ],
      "include_dirs": [
        "webtransport-deps/mbedtls/include",
        "webtransport-deps/mbedtls/library",
        "webtransport-deps/mbedtls/3rdparty/everest/include",
        "webtransport-deps/mbedtls/3rdparty/p256-m",
        "webtransport-deps/mbedtls/3rdparty/p256-m/p256-m"
      ],
      "defines": [],
      "type": "static_library"
    },
    {
      "target_name": "mbedx509",
      "sources": [
        "webtransport-deps/mbedtls/library/pkcs7.c",
        "webtransport-deps/mbedtls/library/x509.c",
        "webtransport-deps/mbedtls/library/x509_create.c",
        "webtransport-deps/mbedtls/library/x509_crl.c",
        "webtransport-deps/mbedtls/library/x509_crt.c",
        "webtransport-deps/mbedtls/library/x509_csr.c",
        "webtransport-deps/mbedtls/library/x509write.c",
        "webtransport-deps/mbedtls/library/x509write_crt.c",
        "webtransport-deps/mbedtls/library/x509write_csr.c"
      ],
      "include_dirs": [
        "webtransport-deps/mbedtls/include",
        "webtransport-deps/mbedtls/library",
        "webtransport-deps/mbedtls/3rdparty/everest/include",
        "webtransport-deps/mbedtls/3rdparty/p256-m",
        "webtransport-deps/mbedtls/3rdparty/p256-m/p256-m"
      ],
      "defines": [],
      "type": "static_library"
    },
    {
      "target_name": "mbedcrypto",
      # Optional drivers compile to empty objects with the default Mbed TLS
      # configuration. Keep them in the crypto archive rather than creating
      # separate archives with no symbols (which macOS libtool warns about).
      "sources": [
        "webtransport-deps/mbedtls/3rdparty/everest/library/Hacl_Curve25519_joined.c",
        "webtransport-deps/mbedtls/3rdparty/everest/library/everest.c",
        "webtransport-deps/mbedtls/3rdparty/everest/library/x25519.c",
        "webtransport-deps/mbedtls/3rdparty/p256-m/p256-m/p256-m.c",
        "webtransport-deps/mbedtls/3rdparty/p256-m/p256-m_driver_entrypoints.c",
        "webtransport-deps/mbedtls/library/aes.c",
        "webtransport-deps/mbedtls/library/aesce.c",
        "webtransport-deps/mbedtls/library/aesni.c",
        "webtransport-deps/mbedtls/library/aria.c",
        "webtransport-deps/mbedtls/library/asn1parse.c",
        "webtransport-deps/mbedtls/library/asn1write.c",
        "webtransport-deps/mbedtls/library/base64.c",
        "webtransport-deps/mbedtls/library/bignum.c",
        "webtransport-deps/mbedtls/library/bignum_core.c",
        "webtransport-deps/mbedtls/library/bignum_mod.c",
        "webtransport-deps/mbedtls/library/bignum_mod_raw.c",
        "webtransport-deps/mbedtls/library/block_cipher.c",
        "webtransport-deps/mbedtls/library/camellia.c",
        "webtransport-deps/mbedtls/library/ccm.c",
        "webtransport-deps/mbedtls/library/chacha20.c",
        "webtransport-deps/mbedtls/library/chachapoly.c",
        "webtransport-deps/mbedtls/library/cipher.c",
        "webtransport-deps/mbedtls/library/cipher_wrap.c",
        "webtransport-deps/mbedtls/library/cmac.c",
        "webtransport-deps/mbedtls/library/constant_time.c",
        "webtransport-deps/mbedtls/library/ctr_drbg.c",
        "webtransport-deps/mbedtls/library/des.c",
        "webtransport-deps/mbedtls/library/dhm.c",
        "webtransport-deps/mbedtls/library/ecdh.c",
        "webtransport-deps/mbedtls/library/ecdsa.c",
        "webtransport-deps/mbedtls/library/ecjpake.c",
        "webtransport-deps/mbedtls/library/ecp.c",
        "webtransport-deps/mbedtls/library/ecp_curves.c",
        "webtransport-deps/mbedtls/library/entropy.c",
        "webtransport-deps/mbedtls/library/entropy_poll.c",
        "webtransport-deps/mbedtls/library/error.c",
        "webtransport-deps/mbedtls/library/gcm.c",
        "webtransport-deps/mbedtls/library/hkdf.c",
        "webtransport-deps/mbedtls/library/hmac_drbg.c",
        "webtransport-deps/mbedtls/library/lmots.c",
        "webtransport-deps/mbedtls/library/lms.c",
        "webtransport-deps/mbedtls/library/md.c",
        "webtransport-deps/mbedtls/library/md5.c",
        "webtransport-deps/mbedtls/library/memory_buffer_alloc.c",
        "webtransport-deps/mbedtls/library/nist_kw.c",
        "webtransport-deps/mbedtls/library/oid.c",
        "webtransport-deps/mbedtls/library/padlock.c",
        "webtransport-deps/mbedtls/library/pem.c",
        "webtransport-deps/mbedtls/library/pk.c",
        "webtransport-deps/mbedtls/library/pk_ecc.c",
        "webtransport-deps/mbedtls/library/pk_wrap.c",
        "webtransport-deps/mbedtls/library/pkcs12.c",
        "webtransport-deps/mbedtls/library/pkcs5.c",
        "webtransport-deps/mbedtls/library/pkparse.c",
        "webtransport-deps/mbedtls/library/pkwrite.c",
        "webtransport-deps/mbedtls/library/platform.c",
        "webtransport-deps/mbedtls/library/platform_util.c",
        "webtransport-deps/mbedtls/library/poly1305.c",
        "webtransport-deps/mbedtls/library/psa_crypto.c",
        "webtransport-deps/mbedtls/library/psa_crypto_aead.c",
        "webtransport-deps/mbedtls/library/psa_crypto_cipher.c",
        "webtransport-deps/mbedtls/library/psa_crypto_client.c",
        "webtransport-deps/mbedtls/library/psa_crypto_driver_wrappers_no_static.c",
        "webtransport-deps/mbedtls/library/psa_crypto_ecp.c",
        "webtransport-deps/mbedtls/library/psa_crypto_ffdh.c",
        "webtransport-deps/mbedtls/library/psa_crypto_hash.c",
        "webtransport-deps/mbedtls/library/psa_crypto_mac.c",
        "webtransport-deps/mbedtls/library/psa_crypto_pake.c",
        "webtransport-deps/mbedtls/library/psa_crypto_random.c",
        "webtransport-deps/mbedtls/library/psa_crypto_rsa.c",
        "webtransport-deps/mbedtls/library/psa_crypto_se.c",
        "webtransport-deps/mbedtls/library/psa_crypto_slot_management.c",
        "webtransport-deps/mbedtls/library/psa_crypto_storage.c",
        "webtransport-deps/mbedtls/library/psa_its_file.c",
        "webtransport-deps/mbedtls/library/psa_util.c",
        "webtransport-deps/mbedtls/library/ripemd160.c",
        "webtransport-deps/mbedtls/library/rsa.c",
        "webtransport-deps/mbedtls/library/rsa_alt_helpers.c",
        "webtransport-deps/mbedtls/library/sha1.c",
        "webtransport-deps/mbedtls/library/sha256.c",
        "webtransport-deps/mbedtls/library/sha3.c",
        "webtransport-deps/mbedtls/library/sha512.c",
        "webtransport-deps/mbedtls/library/threading.c",
        "webtransport-deps/mbedtls/library/timing.c",
        "webtransport-deps/mbedtls/library/version.c",
        "webtransport-deps/mbedtls/library/version_features.c"
      ],
      "include_dirs": [
        "webtransport-deps/mbedtls/include",
        "webtransport-deps/mbedtls/library",
        "webtransport-deps/mbedtls/3rdparty/everest/include",
        "webtransport-deps/mbedtls/3rdparty/everest/include/everest",
        "webtransport-deps/mbedtls/3rdparty/everest/include/everest/kremlib",
        "webtransport-deps/mbedtls/3rdparty/p256-m",
        "webtransport-deps/mbedtls/3rdparty/p256-m/p256-m"
      ],
      "defines": [],
      "type": "static_library"
    },
    {
      "target_name": "pdg_webtransport",
      "dependencies": [
        "picohttp_core",
        "picoquic_log",
        "picoquic_core",
        "picotls_minicrypto",
        "picotls_core",
        "mbedtls",
        "mbedx509",
        "mbedcrypto"
      ],
      "sources": [
        "src/sys/webtransport/pdg_webtransport.cpp"
      ],
      "include_dirs": [
        "webtransport-deps/picotls-cxx-compat",
        "src/sys/webtransport",
        "deps",
        "webtransport-deps/picotls/include",
        "webtransport-deps/picoquic/picoquic",
        "webtransport-deps/picoquic/picohttp",
        "webtransport-deps/mbedtls/include",
        "webtransport-deps/picoquic/picoquic_mbedtls"
      ],
      "cflags_cc": [
        "-std=c++17"
      ],
      "cflags_cc!": [
        "-fno-exceptions",
        "-fno-rtti"
      ],
      "xcode_settings": {
        "CLANG_CXX_LANGUAGE_STANDARD": "c++17",
        # Keep standard exception RTTI shared with the PDG bindings. Without
        # this, libc++ emits private type information and their catches fail.
        "GCC_ENABLE_CPP_RTTI": "YES",
        "GCC_ENABLE_CPP_EXCEPTIONS": "YES"
      },
      "conditions": [
        # Match the GCC addon policy for compact bridge statements.
        ["OS==\"linux\" and clang==0", {"cflags_cc": ["-Wno-misleading-indentation"]}],
        [
          "OS==\"win\"",
          {
            "include_dirs": [
              "webtransport-deps/picotls-cxx-compat",
              "webtransport-deps/picotls/picotlsvs/picotls"
            ],
            "defines": [
              "NOMINMAX"
            ],
            "msvs_settings": {
              "VCCLCompilerTool": {
                "ExceptionHandling": 1
              }
            },
            "libraries": [
              "-lcrypt32.lib",
              "-lws2_32.lib"
            ]
          }
        ],
        [
          "OS==\"mac\"",
          {
            "link_settings": {
              "libraries": [
                "-framework Security",
                "-framework CoreFoundation"
              ]
            }
          }
        ],
        [
          "pdg_webtransport_crypto==\"openssl\"",
          {
            "dependencies!": [
              "mbedtls",
              "mbedx509",
              "mbedcrypto"
            ],
            "dependencies": [
              "picotls_openssl"
            ],
            "defines": [
              "PDG_WEBTRANSPORT_OPENSSL"
            ]
          }
        ]
      ],
      "type": "static_library"
    },
    {
      "target_name": "picotls_openssl",
      # Match the other Picotls targets: upstream uses partial initializers
      # and mixed signed sizes. Keep these suppressions out of PDG sources.
      "cflags": [
        "-Wno-sign-compare",
        "-Wno-missing-field-initializers"
      ],
      "xcode_settings": {
        "OTHER_CFLAGS": [
          "-Wno-sign-compare",
          "-Wno-missing-field-initializers"
        ]
      },
      "type": "static_library",
      "conditions": [
        [
          "OS==\"win\" and pdg_webtransport_crypto==\"openssl\"",
          {
            "sources!": ["webtransport-deps/picotls/lib/openssl.c"],
            "sources": ["webtransport-deps/picotls-openssl-node.c"],
            "include_dirs": ["webtransport-deps/picotls/lib"]
          }
        ]
      ],
      "sources": [
        "webtransport-deps/picotls/lib/openssl.c"
      ],
      "include_dirs": [
        "webtransport-deps/picotls/include"
      ]
    }
  ],
  "variables": {
    "pdg_webtransport_crypto%": "<!(node -p \"require('./prepare-webtransport').provider()\")"
  }
}
