# Keep third-party cache options and install rules outside PDG's CMake project.
include(ExternalProject)
set(pdg_wt_build "${PDG_SOURCE_DIR}/build/webtransport/desktop-${BUILD_SUBDIR}")
set(PDG_WEBTRANSPORT_CRYPTO "OPENSSL" CACHE STRING "WebTransport crypto provider: OPENSSL or MBEDTLS")
set(pdg_wt_args -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DPDG_WEBTRANSPORT_CRYPTO=${PDG_WEBTRANSPORT_CRYPTO})
if(PDG_WEBTRANSPORT_CRYPTO STREQUAL "OPENSSL")
    # Reuse the exact OpenSSL built into this checkout's embedded Node runtime.
    # The combined Node archive contains both libssl and libcrypto.
    set(pdg_wt_openssl "${PDG_NODE_RELEASE_DIR}/libopenssl.a")
    if(WIN32)
        set(pdg_wt_openssl "${PDG_NODE_RELEASE_DIR}/lib/openssl.lib")
    endif()
    if(NOT EXISTS "${pdg_wt_openssl}")
        # Frontends configure PDG before generating the rules that build Node.
        # The archive is required when this ExternalProject builds, not here.
        message(STATUS "Node's OpenSSL archive will be available after building the node target")
    endif()
    list(APPEND pdg_wt_args
        "-DOPENSSL_INCLUDE_DIR=${PDG_SOURCE_DIR}/deps/node/deps/openssl/openssl/include"
        "-DOPENSSL_CRYPTO_LIBRARY=${pdg_wt_openssl}"
        "-DOPENSSL_SSL_LIBRARY=${pdg_wt_openssl}")
    if(MSVC)
        # FindOpenSSL selects the MSVC configuration libraries before assigning
        # OPENSSL_*_LIBRARY. Both PDG configurations use Release Node's /MT archive.
        foreach(name LIB_EAY_RELEASE LIB_EAY_DEBUG SSL_EAY_RELEASE SSL_EAY_DEBUG)
            list(APPEND pdg_wt_args "-D${name}=${pdg_wt_openssl}")
        endforeach()
    endif()
endif()
set(pdg_wt_bundle_name pdg_webtransport_all)
if(MSVC)
    # pdg links Release Node and uses /MT even for its Debug executable.
    set(pdg_wt_bundle_name pdg_webtransport_pdg_mt)
    list(APPEND pdg_wt_args "-DPDG_WEBTRANSPORT_ARCHIVE_NAME=${pdg_wt_bundle_name}")
    list(APPEND pdg_wt_args -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded)
    set(pdg_wt_build_command BUILD_COMMAND "${CMAKE_COMMAND}" --build <BINARY_DIR> --config Release --target pdg_webtransport_bundle --parallel)
endif()
foreach(name CMAKE_C_COMPILER CMAKE_CXX_COMPILER CMAKE_OSX_SYSROOT CMAKE_OSX_ARCHITECTURES CMAKE_OSX_DEPLOYMENT_TARGET CMAKE_TOOLCHAIN_FILE CMAKE_MSVC_RUNTIME_LIBRARY)
    if(MSVC AND name STREQUAL "CMAKE_MSVC_RUNTIME_LIBRARY")
        continue()
    endif()
    if(DEFINED ${name} AND NOT "${${name}}" STREQUAL "")
        list(APPEND pdg_wt_args "-D${name}=${${name}}")
    endif()
endforeach()
# Optional source overrides support offline builds without sharing platform objects.
set(pdg_wt_source_overrides PICOQUIC PICOTLS)
if(PDG_WEBTRANSPORT_CRYPTO STREQUAL "MBEDTLS")
    list(APPEND pdg_wt_source_overrides MBEDTLS)
endif()
foreach(name IN LISTS pdg_wt_source_overrides)
    if(DEFINED FETCHCONTENT_SOURCE_DIR_${name})
        list(APPEND pdg_wt_args "-DFETCHCONTENT_SOURCE_DIR_${name}=${FETCHCONTENT_SOURCE_DIR_${name}}")
    endif()
endforeach()
set(pdg_wt_archive "${pdg_wt_build}/${CMAKE_STATIC_LIBRARY_PREFIX}${pdg_wt_bundle_name}${CMAKE_STATIC_LIBRARY_SUFFIX}")
ExternalProject_Add(pdg-webtransport-build
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/sys/webtransport"
    BINARY_DIR "${pdg_wt_build}"
    CMAKE_ARGS ${pdg_wt_args}
    ${pdg_wt_build_command}
    # The default recursive build inherits Make's jobserver; the bundle is ALL.
    BUILD_ALWAYS TRUE INSTALL_COMMAND "" BUILD_BYPRODUCTS "${pdg_wt_archive}")
add_library(pdg-webtransport-native STATIC IMPORTED GLOBAL)
set_target_properties(pdg-webtransport-native PROPERTIES IMPORTED_LOCATION "${pdg_wt_archive}")
add_dependencies(pdg-webtransport-native pdg-webtransport-build)
target_link_libraries(pdg pdg-webtransport-native)
target_compile_definitions(pdg PRIVATE PDG_USE_WEBTRANSPORT)
if(APPLE)
    target_link_libraries(pdg "-framework Security" "-framework CoreFoundation")
elseif(WIN32)
    target_link_libraries(pdg crypt32 ws2_32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(pdg Threads::Threads)
endif()

add_custom_command(TARGET pdg POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/sys/webtransport/THIRD_PARTY_NOTICES.txt" "$<TARGET_FILE_DIR:pdg>/WebTransport-Licenses.txt")
