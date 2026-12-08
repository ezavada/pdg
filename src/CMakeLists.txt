# CMake v4

if(MSVC AND USE_CHIPMUNK)
    # Upstream Chipmunk's MSVC CMake targets compile .c files as C++. Its
    # private functions therefore have C++ linkage, unlike node-gyp's C build.
    set_property(SOURCE sys/physicsbody.cpp APPEND PROPERTY
        COMPILE_DEFINITIONS PDG_CHIPMUNK_PRIVATE_CPP_LINKAGE=1)
endif()

SET( PDG_SOURCES  
	sys/animated.cpp
	sys/sound-controls.cpp
	sys/sound-groups.cpp
	sys/sound-settings.cpp
	sys/sound-emitter.cpp
	sys/sound-spatial.cpp
	sys/sound-definition.cpp
	sys/drawing-audio.cpp
	sys/sound-portable.cpp
	sys/sound-output.cpp
	sys/sound-output-openal.cpp
	sys/sound-output-xaudio2.cpp
	sys/sound-wave.cpp
	sys/sound-pitch.cpp
	sys/sound-decoders.cpp
	sys/sound-decoders-windows.cpp
	sys/sound-decoders-ffmpeg.cpp
	sys/sound-pcm-stream.cpp
	sys/bone.cpp
	sys/scene.cpp
	sys/camera.cpp
	sys/inputmanager.cpp
	sys/particle.cpp
	sys/physicsbody.cpp
	sys/physics-script.cpp
	sys/jointattributes.cpp
	sys/gear.cpp
	sys/ik.cpp
	sys/collider.cpp
	sys/animationpose.cpp
	sys/animationcontroller.cpp
	sys/animationphysics.cpp
	sys/animationtargets.cpp
	sys/animationdrawing.cpp
	sys/attributes.cpp
	sys/animatedattributes.cpp
	sys/ConvertUTF.c
	sys/collisiondetection.cpp
	sys/color.cpp
	sys/deserializer.cpp
	sys/drawing.cpp
	sys/eventemitter.cpp
	sys/eventmanager.cpp
	sys/font-impl.cpp
	sys/font-fallback.cpp
	sys/graphics-manager.cpp
	sys/graphics-opengl.cpp
	sys/image.cpp
	sys/image-opengl.cpp
	sys/imagecache-opengl.cpp
	sys/imagecache-opengl-v2.cpp
	sys/log.cpp
	sys/opengl-state-cache.cpp
	sys/os.cpp
	sys/pdg-main.cpp
	sys/resource.cpp
	sys/serializer.cpp
	sys/spline.cpp
	sys/polygon.cpp
	sys/port-renderer.cpp
	sys/sprite.cpp
	sys/spritelayer.cpp
	sys/spritemanager.cpp
	sys/textcache-opengl.cpp
	sys/tilelayer.cpp
	sys/tilegrid.cpp
	sys/layergroup.cpp
	sys/timermanager.cpp
	sys/userdata.cpp
)

SET(PDG_HEADLESS_GUI_SOURCES
	sys/font-impl.cpp
	sys/font-fallback.cpp
	sys/graphics-manager.cpp
	sys/graphics-opengl.cpp
	sys/image-opengl.cpp
	sys/imagecache-opengl.cpp
	sys/imagecache-opengl-v2.cpp
	sys/opengl-state-cache.cpp
	sys/port-renderer.cpp
	sys/textcache-opengl.cpp
)

SET(PDG_WITH_GLFW OFF)
IF(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    SET_SOURCE_FILES_PROPERTIES(sys/sound-pitch.cpp sys/sound-decoders.cpp PROPERTIES COMPILE_OPTIONS -O2)
ENDIF()

IF(PDG_HEADLESS)
	ADD_DEFINITIONS(-DPDG_NO_GUI)
	LIST(REMOVE_ITEM PDG_SOURCES ${PDG_HEADLESS_GUI_SOURCES})
ENDIF()

SET(PDG_SOUND "AUTO" CACHE STRING "Audio support: AUTO, ON, OFF")
SET_PROPERTY(CACHE PDG_SOUND PROPERTY STRINGS AUTO ON OFF)
IF(NOT PDG_SOUND MATCHES "^(AUTO|ON|OFF)$")
    MESSAGE(FATAL_ERROR "PDG_SOUND must be AUTO, ON or OFF")
ENDIF()
IF(PDG_SOUND STREQUAL "OFF")
    ADD_DEFINITIONS(-DPDG_NO_SOUND)
ELSEIF(NOT APPLE AND NOT WIN32 AND NOT EMSCRIPTEN)
    IF(PDG_SOUND STREQUAL "ON" OR NOT PDG_HEADLESS)
        FIND_PACKAGE(OpenAL QUIET)
        FIND_PACKAGE(PkgConfig QUIET)
        IF(PkgConfig_FOUND)
            PKG_CHECK_MODULES(PDG_FFMPEG QUIET IMPORTED_TARGET libavformat>=59 libavcodec>=59 libavutil>=57 libswresample>=4)
        ENDIF()
        IF(OPENAL_FOUND AND PDG_FFMPEG_FOUND)
            ADD_DEFINITIONS(-DPDG_USE_OPENAL -DPDG_USE_FFMPEG)
            INCLUDE_DIRECTORIES(${OPENAL_INCLUDE_DIR})
            SET(PDG_OPENAL_LIBRARY ${OPENAL_LIBRARY})
        ELSEIF(PDG_SOUND STREQUAL "ON")
            MESSAGE(FATAL_ERROR "PDG_SOUND=ON requires OpenAL and FFmpeg development files (libavformat>=59, libavcodec>=59, libavutil>=57, libswresample>=4)")
        ELSE()
            MESSAGE(STATUS "OpenAL or FFmpeg not found: sound disabled (use PDG_SOUND=ON to require it)")
            ADD_DEFINITIONS(-DPDG_NO_SOUND)
        ENDIF()
    ELSE()
        ADD_DEFINITIONS(-DPDG_NO_SOUND)
    ENDIF()
ENDIF()

SET( PDG_INCLUDE_DIRECTORIES 
    ${PDG_SOURCE_DIR}/deps
	${PDG_SOURCE_DIR}/src/inc 
	${PDG_SOURCE_DIR}/src/sys
)

SET (PDG_JAVASCRIPT_BINDINGS_SOURCES 
	bindings/javascript/memblock.cpp
	bindings/javascript/v8/pdg_v8_support.cpp
	bindings/generated/v8/pdg_script_impl.cpp
	bindings/generated/v8/pdg_interfaces.cpp
	bindings/generated/v8/physics/cp_arbiter.cpp
	bindings/generated/v8/physics/cp_constraint.cpp
	bindings/generated/v8/physics/cp_space.cpp
	bindings/generated/v8/physics/collider.cpp
	bindings/generated/v8/physics/physics_body.cpp
	bindings/generated/v8/physics/joint.cpp
	bindings/generated/v8/core/config_manager.cpp
	bindings/generated/v8/core/log_manager.cpp
	bindings/generated/v8/core/event_manager.cpp
	bindings/generated/v8/core/event_emitter.cpp
	bindings/generated/v8/core/timer_manager.cpp
	bindings/generated/v8/data/file_manager.cpp
	bindings/generated/v8/data/mem_block.cpp
	bindings/generated/v8/data/resource_manager.cpp
	bindings/generated/v8/data/serializer.cpp
	bindings/generated/v8/data/serializable.cpp
	bindings/generated/v8/data/deserializer.cpp
	bindings/generated/v8/graphics/graphics_manager.cpp
	bindings/generated/v8/graphics/image.cpp
	bindings/generated/v8/graphics/port.cpp
	bindings/generated/v8/graphics/spline.cpp
	bindings/generated/v8/graphics/polygon.cpp
	bindings/generated/v8/graphics/drawing.cpp
	bindings/generated/v8/graphics/element_ref.cpp
	bindings/generated/v8/graphics/font.cpp
	bindings/generated/v8/graphics/attributes.cpp
	bindings/generated/v8/graphics/animated_attributes.cpp
	bindings/generated/v8/animation/animated.cpp
	bindings/generated/v8/animation/animation_helper.cpp
	bindings/generated/v8/animation/animation_script.cpp
	bindings/generated/v8/animation/scene.cpp
	bindings/generated/v8/animation/camera.cpp
	bindings/generated/v8/animation/bone.cpp
	bindings/generated/v8/animation/part.cpp
	bindings/generated/v8/animation/particle.cpp
	bindings/generated/v8/animation/particle_emitter.cpp
	bindings/generated/v8/animation/sprite.cpp
	bindings/generated/v8/animation/sprite_layer.cpp
	bindings/generated/v8/animation/tile_layer.cpp
	bindings/generated/v8/audio/sound_manager.cpp
	bindings/generated/v8/audio/sound.cpp
	bindings/node/pdg_node.cpp
)

IF(NOT USE_CHIPMUNK)
    LIST(REMOVE_ITEM PDG_JAVASCRIPT_BINDINGS_SOURCES
        bindings/generated/v8/physics/cp_arbiter.cpp
        bindings/generated/v8/physics/cp_constraint.cpp
        bindings/generated/v8/physics/cp_space.cpp)
ENDIF()

# These checked-in generated files intentionally discard V8 Maybe<bool>
# setters; keep that legacy pattern isolated from project-owned sources.
IF(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
	SET_SOURCE_FILES_PROPERTIES(
		bindings/generated/v8/pdg_interfaces.cpp
		bindings/generated/v8/graphics/attributes.cpp
		bindings/generated/v8/graphics/animated_attributes.cpp
		PROPERTIES COMPILE_OPTIONS "-Wno-unused-result"
	)
ENDIF()

SET (PDG_JAVASCRIPT_BINDINGS_INCLUDE_DIRECTORIES 
	${PDG_SOURCE_DIR}/src/bindings/javascript
	${PDG_SOURCE_DIR}/src/bindings/javascript/v8
	${PDG_SOURCE_DIR}/src/bindings/generated/v8
	${PDG_SOURCE_DIR}/src/bindings/node
)

SET (PDG_NODE_INCLUDE_DIRECTORIES
	${PDG_SOURCE_DIR}/deps/node/src
	${PDG_SOURCE_DIR}/deps/node/deps/cares/include
	${PDG_SOURCE_DIR}/deps/node/deps/uv/include
	${PDG_SOURCE_DIR}/deps/node/deps/v8
	${PDG_SOURCE_DIR}/deps/node/deps/v8/include
)

IF(CAN_BUILD_JSC_INTERFACES)
	LIST(APPEND PDG_JAVASCRIPT_BINDINGS_INCLUDE_DIRECTORIES
		${PDG_SOURCE_DIR}/src/bindings/generated/jsc
	)
ENDIF()

SET (PDG_JAVASCRIPT_BINDINGS_LINK_DIRECTORIES 
)

SET (PNG_SOURCES
	${PDG_SOURCE_DIR}/deps/png/png.c
	${PDG_SOURCE_DIR}/deps/png/pngerror.c
	${PDG_SOURCE_DIR}/deps/png/pngget.c
	${PDG_SOURCE_DIR}/deps/png/pngmem.c
	${PDG_SOURCE_DIR}/deps/png/pngpread.c
	${PDG_SOURCE_DIR}/deps/png/pngwrite.c
	${PDG_SOURCE_DIR}/deps/png/pngread.c
	${PDG_SOURCE_DIR}/deps/png/pngrio.c
	${PDG_SOURCE_DIR}/deps/png/pngwio.c
	${PDG_SOURCE_DIR}/deps/png/pngrtran.c
	${PDG_SOURCE_DIR}/deps/png/pngwtran.c
	${PDG_SOURCE_DIR}/deps/png/pngrutil.c
	${PDG_SOURCE_DIR}/deps/png/pngwutil.c
	${PDG_SOURCE_DIR}/deps/png/pngset.c
	${PDG_SOURCE_DIR}/deps/png/pngtrans.c
)

IF( USE_SPRITER )
	# Add SpriterPlusPlus include directories
	INCLUDE_DIRECTORIES(SYSTEM
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/example
		${PDG_SOURCE_DIR}/deps
	)
	
	# Get all SpriterPlusPlus source files
	FILE(GLOB_RECURSE SPRITERPLUSPLUS_SOURCES 
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/spriterengine/*.cpp
	)
	
	# Add TinyXML2 and its Spriter adapters
	SET( SPRITERPLUSPLUS_SOURCES
		${SPRITERPLUSPLUS_SOURCES}
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2/tinyxml2.cpp
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/example/override/tinyxmlspriterfiledocumentwrapper.cpp
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/example/override/tinyxmlspriterfileelementwrapper.cpp
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/example/override/tinyxmlspriterfileattributewrapper.cpp
	)

	# Vendored SpriterPlusPlus is warning-cleaned at the build boundary so its
	# source can remain an unmodified upstream snapshot.
	IF(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
		SET_SOURCE_FILES_PROPERTIES(${SPRITERPLUSPLUS_SOURCES} PROPERTIES
			COMPILE_OPTIONS "-Wno-deprecated-declarations;-Wno-nonnull;-Wno-overloaded-virtual;-Wno-reorder-ctor"
		)
	ELSEIF(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
		SET_SOURCE_FILES_PROPERTIES(${SPRITERPLUSPLUS_SOURCES} PROPERTIES
			COMPILE_OPTIONS "-Wno-deprecated-declarations;-Wno-nonnull;-Wno-overloaded-virtual;-Wno-reorder"
		)
	ENDIF()
	
	SET( SPRITER_FILES 
		${SPRITERPLUSPLUS_SOURCES}
		sys/spriter/pdg_spriter_pose.cpp
		sys/spriter/pdg_file_factory.cpp
		sys/spriter/pdg_object_factory.cpp
		sys/spriter/pdg_image_file.cpp
		sys/spriter/pdg_point_instance_info.cpp
		sys/spriter/pdg_bone_instance_info.cpp
		sys/spriter/pdg_box_instance_info.cpp
		sys/spriter/pdg_spriter_file_document_wrapper.cpp
	)
	ADD_DEFINITIONS ( -DPDG_SPRITER_SUPPORT )
ELSE( USE_SPRITER )
	SET( SPRITER_FILES )
ENDIF( USE_SPRITER )

IF( MACOSX )
	IF(PDG_HEADLESS)
		SET( PLATFORM_FILES
			sys/macosx/platform-events-macosx.cpp
			sys/pdg-lib.cpp
			sys/macosx/internals-macosx.mm
			sys/macosx/platform-image-macosx.mm
		)
	ELSEIF( USE_GLFW_MAC ) 
		SET(PDG_WITH_GLFW ON)
		ADD_DEFINITIONS ( -DPDG_USE_GLFW )
		SET( PLATFORM_FILES 
			sys/glfw/platform-graphics-glfw.cpp
			sys/glfw/platform-events-glfw.cpp
			sys/pdg-lib.cpp
		)
	ELSE( USE_GLFW_MAC )
		SET( PLATFORM_FILES 
			sys/macosx/pdg-lib-macosx.mm
			sys/macosx/pdg-opengl-view.mm
			sys/macosx/platform-graphics-macosx.mm
			sys/macosx/platform-events-macosx.cpp
		)
	ENDIF()
	SET( PLATFORM_FILES
		${PLATFORM_FILES}
		sys/unix/os-unix.cpp
		sys/macosx/config-macosx.cpp
		sys/macosx/platform-dirs-macosx.cpp
		sys/macosx/sound-macosx.cpp
		sys/macosx/sound-mgr-macosx.cpp
		sys/macosx/audio_cleanup_manager.cpp
	)
	IF(NOT PDG_HEADLESS)
		LIST(APPEND PLATFORM_FILES
			sys/macosx/graphics-macosx-opengl.cpp
			sys/macosx/internals-macosx.mm
			sys/macosx/platform-image-macosx.mm
		)
		SET( PLATFORM_LIBS
			${APPKIT} ${APPSERVICES} ${COREFOUND} ${AUDIOTOOLBOX} ${IOKIT}
		)
		# Silence OpenGL deprecation warnings on macOS
		ADD_DEFINITIONS ( -DGL_SILENCE_DEPRECATION )
	ELSE()
		SET( PLATFORM_LIBS
			${APPKIT} ${COREFOUND} ${AUDIOTOOLBOX} ${IOKIT}
		)
	ENDIF()
ENDIF( MACOSX )

IF( WIN32 )
	IF(PDG_HEADLESS)
		SET( PLATFORM_FILES 
			sys/win32/platform-events-win32.cpp
    		sys/pdg-lib.cpp
			sys/win32/config-win32.cpp
			sys/win32/crash-handler-win32.cpp
			sys/win32/os-win32.cpp
			sys/win32/platform-win32.cpp
			sys/win32/sound-directx.cpp
			sys/win32/sound-mgr-directx.cpp
			sys/image-png.cpp
			sys/image-jpeg.cpp
			${PNG_SOURCES}
		)
		ADD_DEFINITIONS ( -DPDG_USE_LIBPNG )
	ELSE()
		SET(PDG_WITH_GLFW ON)
		SET( PLATFORM_FILES 
			sys/glfw/platform-graphics-glfw.cpp
			sys/glfw/platform-events-glfw.cpp
			sys/win32/graphics-win32-opengl.cpp
    		sys/pdg-lib.cpp
			sys/win32/config-win32.cpp
			sys/win32/crash-handler-win32.cpp
			sys/win32/os-win32.cpp
			sys/win32/platform-win32.cpp
			sys/win32/sound-directx.cpp
			sys/win32/sound-mgr-directx.cpp
			sys/image-png.cpp
			sys/image-jpeg.cpp
			${PNG_SOURCES}
		)
		ADD_DEFINITIONS ( -DPDG_USE_GLFW -DPDG_USE_LIBPNG )
	ENDIF()
	ADD_DEFINITIONS ( /D "_ITERATOR_DEBUG_LEVEL=0" /D UNICODE /D _UNICODE /D _CRT_SECURE_NO_WARNINGS /wd4244)
	# Suppress SpriterPlusPlus virtual function warnings (Clang-only; MSVC does not use -Wno-*)
	IF(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
		ADD_DEFINITIONS ( -Wno-overloaded-virtual )
	ENDIF()
ELSE( WIN32 )
    ADD_DEFINITIONS ( -DV8_IMMINENT_DEPRECATION_WARNINGS -Wdeprecated-declarations )
ENDIF( WIN32 )

# Add JPEG support for Unix/Linux platforms
IF( NOT MACOSX AND NOT WIN32 )
	# The bundled PNG sources need their configuration even in a fresh, headless
	# CMake checkout. Keep generated headers outside the vendored source tree.
	CONFIGURE_FILE(${PDG_SOURCE_DIR}/deps/png/scripts/pnglibconf.h.prebuilt
		${CMAKE_CURRENT_BINARY_DIR}/png-config/pnglibconf.h COPYONLY)
	INCLUDE_DIRECTORIES(${CMAKE_CURRENT_BINARY_DIR}/png-config)
	# This source list uses the portable decoder, without arm/ NEON objects.
	SET_SOURCE_FILES_PROPERTIES(${PNG_SOURCES} PROPERTIES COMPILE_DEFINITIONS PNG_ARM_NEON_OPT=0)
	SET( PLATFORM_FILES
		sys/pdg-lib.cpp
		sys/unix/os-unix.cpp
		sys/unix/config-unix.cpp
		sys/unix/sound-unix.cpp
		sys/unix/platform-unix.cpp
		sys/image-png.cpp
		sys/image-jpeg.cpp
		${PNG_SOURCES}
	)
	IF(PDG_HEADLESS)
		LIST(APPEND PLATFORM_FILES sys/glfw/platform-events-glfw.cpp)
		ADD_DEFINITIONS ( -DPDG_USE_LIBPNG )
	ELSE()
		SET(PDG_WITH_GLFW ON)
		LIST(APPEND PLATFORM_FILES
			sys/glfw/platform-graphics-glfw.cpp
			sys/glfw/platform-events-glfw.cpp
			sys/unix/graphics-unix-opengl.cpp
		)
		ADD_DEFINITIONS ( -DPDG_USE_GLFW -DPDG_USE_LIBPNG )
	ENDIF()
ENDIF( NOT MACOSX AND NOT WIN32 )

IF(NOT MACOSX)
	ADD_COMPILE_DEFINITIONS("$<$<NOT:$<BOOL:$<TARGET_PROPERTY:PDG_DISABLE_LIBJPEG>>>:PDG_USE_LIBJPEG>")
ENDIF()

# Store link directories for later use with target_link_directories
SET( NODE_LINK_DIRS ${PDG_NODE_RELEASE_DIR} )

IF(PDG_WITH_GLFW)
	IF( MACOSX )
		IF( USE_GLFW_MAC ) 
			SET( GLFW_LINK_DIRS ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src )
		ENDIF( USE_GLFW_MAC )
	ELSE( MACOSX )
		SET( GLFW_LINK_DIRS ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src )
	ENDIF( MACOSX )
ELSE()
	SET(GLFW_LINK_DIRS)
ENDIF()

IF(PDG_WITH_GLFW)
	SET(PDG_PLATFORM_GLFW_INCLUDE_DIRS ${PDG_SOURCE_DIR}/deps/glfw/include)
ELSE()
	SET(PDG_PLATFORM_GLFW_INCLUDE_DIRS)
ENDIF()

IF( USE_CHIPMUNK )
	SET( CHIPMUNK_LINK_DIRS ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/chipmunk/src )
	IF(WIN32)
		SET(PDG_CHIPMUNK_LIBRARY "${CHIPMUNK_LINK_DIRS}/$<CONFIG>/chipmunk.lib")
	ENDIF()
	ADD_COMPILE_DEFINITIONS("$<$<NOT:$<BOOL:$<TARGET_PROPERTY:PDG_DISABLE_CHIPMUNK_PHYSICS>>>:PDG_USE_CHIPMUNK_PHYSICS>")
ENDIF( USE_CHIPMUNK )

# Add libjpeg-turbo link directories for Windows
IF( WIN32 )
	SET( LIBJPEG_LINK_DIRS ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/libjpeg-turbo )
	SET(PDG_LIBJPEG_LIBRARY "${LIBJPEG_LINK_DIRS}/$<CONFIG>/jpeg-static.lib")
ENDIF( WIN32 )

SET(PDG_NODE_STATIC_ZLIB_LIB_CANDIDATES
	${PDG_NODE_RELEASE_DIR}/libzlib.a
	${PDG_NODE_RELEASE_DIR}/libzlib_adler32_simd.a
	${PDG_NODE_RELEASE_DIR}/libzlib_arm_crc32.a
	${PDG_NODE_RELEASE_DIR}/libzlib_data_chunk_simd.a
)

SET(PDG_NODE_STATIC_ZLIB_LIBS)
FOREACH(node_zlib_lib ${PDG_NODE_STATIC_ZLIB_LIB_CANDIDATES})
	IF(EXISTS "${node_zlib_lib}")
		LIST(APPEND PDG_NODE_STATIC_ZLIB_LIBS "${node_zlib_lib}")
	ENDIF()
ENDFOREACH()

# Node's optimized inflate archive calls back into the main zlib archive.
# ELF linkers must rescan the group when linking standalone C++ consumers.
IF(NOT MACOSX AND NOT WIN32 AND PDG_NODE_STATIC_ZLIB_LIBS)
	SET(PDG_NODE_STATIC_ZLIB_LIBS
		"-Wl,--start-group" ${PDG_NODE_STATIC_ZLIB_LIBS} "-Wl,--end-group")
ENDIF()

SET(PDG_NODE_NONWIN_LIB_CANDIDATES
	${PDG_NODE_RELEASE_DIR}/libnode.a
	${PDG_NODE_RELEASE_DIR}/libnode_base.a
	${PDG_NODE_RELEASE_DIR}/libffi.a
	${PDG_NODE_RELEASE_DIR}/liblief.a
	${PDG_NODE_RELEASE_DIR}/libnode_crates.a
	${PDG_NODE_RELEASE_DIR}/libuv.a
	${PDG_NODE_RELEASE_DIR}/libuvwasi.a
	${PDG_NODE_RELEASE_DIR}/libicui18n.a
	${PDG_NODE_RELEASE_DIR}/libicuucx.a
	${PDG_NODE_RELEASE_DIR}/libicudata.a
	${PDG_NODE_RELEASE_DIR}/libcares.a
	${PDG_NODE_STATIC_ZLIB_LIB_CANDIDATES}
	${PDG_NODE_RELEASE_DIR}/libnghttp2.a
	${PDG_NODE_RELEASE_DIR}/libhistogram.a
	${PDG_NODE_RELEASE_DIR}/libllhttp.a
	${PDG_NODE_RELEASE_DIR}/libopenssl.a
	${PDG_NODE_RELEASE_DIR}/libsqlite.a
	${PDG_NODE_RELEASE_DIR}/libbrotli.a
	${PDG_NODE_RELEASE_DIR}/libzstd.a
	${PDG_NODE_RELEASE_DIR}/libncrypto.a
	${PDG_NODE_RELEASE_DIR}/libncrypto_engine.a
	${PDG_NODE_RELEASE_DIR}/libsimdutf.a
	${PDG_NODE_RELEASE_DIR}/libsimdjson.a
	${PDG_NODE_RELEASE_DIR}/libabseil.a
	${PDG_NODE_RELEASE_DIR}/libhighway.a
	${PDG_NODE_RELEASE_DIR}/libada.a
	${PDG_NODE_RELEASE_DIR}/libmerve.a
	${PDG_NODE_RELEASE_DIR}/libcrdtp.a
	${PDG_NODE_RELEASE_DIR}/libnbytes.a
	${PDG_NODE_RELEASE_DIR}/libv8_zlib.a
	${PDG_NODE_RELEASE_DIR}/libv8_base_without_compiler.a
	${PDG_NODE_RELEASE_DIR}/libv8_compiler.a
	${PDG_NODE_RELEASE_DIR}/libv8_initializers.a
	${PDG_NODE_RELEASE_DIR}/libv8_libbase.a
	${PDG_NODE_RELEASE_DIR}/libv8_libplatform.a
	${PDG_NODE_RELEASE_DIR}/libv8_snapshot.a
)

SET(PDG_NODE_NONWIN_LIBS)
FOREACH(node_lib ${PDG_NODE_NONWIN_LIB_CANDIDATES})
	IF(EXISTS "${node_lib}")
		LIST(APPEND PDG_NODE_NONWIN_LIBS "${node_lib}")
	ENDIF()
ENDFOREACH()

# Build minizip static library
set(MINIZIP_SRC
    ${PDG_SOURCE_DIR}/deps/minizip/mz_crypt.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_os.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_strm.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_buf.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_mem.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_split.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_zip.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_zip_rw.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_zlib.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_pkcrypt.c
    ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_wzaes.c
    ${PDG_SOURCE_DIR}/deps/minizip/compat/ioapi.c
    ${PDG_SOURCE_DIR}/deps/minizip/compat/unzip.c
    ${PDG_SOURCE_DIR}/deps/minizip/compat/zip.c
)

# Add platform-specific crypto and OS implementation
IF( MACOSX )
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_crypt_apple.c)
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_os_posix.c)
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_os_posix.c)
ELSEIF( WIN32 )
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_crypt_winvista.c)
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_os_win32.c)
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_os_win32.c)
ELSE()
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_crypt_openssl.c)
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_strm_os_posix.c)
    list(APPEND MINIZIP_SRC ${PDG_SOURCE_DIR}/deps/minizip/mz_os_posix.c)
ENDIF()

# Build libtess2 for polygon tessellation
set(LIBTESS2_SRC
    ${PDG_SOURCE_DIR}/deps/libtess2/Source/bucketalloc.c
    ${PDG_SOURCE_DIR}/deps/libtess2/Source/dict.c
    ${PDG_SOURCE_DIR}/deps/libtess2/Source/geom.c
    ${PDG_SOURCE_DIR}/deps/libtess2/Source/mesh.c
    ${PDG_SOURCE_DIR}/deps/libtess2/Source/priorityq.c
    ${PDG_SOURCE_DIR}/deps/libtess2/Source/sweep.c
    ${PDG_SOURCE_DIR}/deps/libtess2/Source/tess.c
)

# Create minizip static library
add_library(minizip_static STATIC ${MINIZIP_SRC})

# Set include directories for minizip
target_include_directories(minizip_static PRIVATE
    ${PDG_SOURCE_DIR}/deps/minizip
    ${PDG_SOURCE_DIR}/deps/minizip/compat
    ${PDG_SOURCE_DIR}/deps/node/deps/zlib
    ${PDG_SOURCE_DIR}/deps/node/deps/v8/third_party/zlib
)

IF( NOT MACOSX AND NOT WIN32 )
	FIND_PACKAGE(OpenSSL REQUIRED COMPONENTS Crypto)
	FIND_PACKAGE(ZLIB REQUIRED)
	TARGET_LINK_LIBRARIES(minizip_static PUBLIC OpenSSL::Crypto ZLIB::ZLIB)
ENDIF()

# Set compile definitions for minizip
target_compile_definitions(minizip_static PRIVATE
    -DHAVE_STDINT_H
    -DHAVE_INTTYPES_H
    -DHAVE_ZLIB
    -DZLIB_COMPAT
    -DHAVE_PKCRYPT
    -DHAVE_WZAES
    -DMZ_EXPORTS
    -DNO_GZIP
    -DNOUNCRYPT
    -DNOCRYPT
)

# minizip is a static archive and does not need to link zlib itself. Every
# consumer below already links Node's zlib, avoiding a duplicate archive on
# the final link line.

# Set runtime library to static for minizip_static on Windows
IF( WIN32 )
	SET_PROPERTY(TARGET minizip_static PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ENDIF( WIN32 )

# Create libtess2 static library
add_library(libtess2_static STATIC ${LIBTESS2_SRC})

# Set include directories for libtess2
target_include_directories(libtess2_static PUBLIC
    ${PDG_SOURCE_DIR}/deps/libtess2/Include
    ${PDG_SOURCE_DIR}/deps/libtess2/Source
)

# Set runtime library to static for libtess2_static on Windows
IF( WIN32 )
	SET_PROPERTY(TARGET libtess2_static PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
ENDIF( WIN32 )

ADD_EXECUTABLE(pdg WIN32 MACOSX_BUNDLE 
	${SPRITER_FILES}
	${PLATFORM_FILES}
	${PDG_SOURCES}
	${PDG_JAVASCRIPT_BINDINGS_SOURCES}
)
OPTION(PDG_USE_WEBTRANSPORT "Enable native HTTP/3 WebTransport clients and listeners" ON)
IF(PDG_USE_WEBTRANSPORT)
    INCLUDE("${CMAKE_CURRENT_SOURCE_DIR}/sys/webtransport/integration.cmake")
ENDIF()

# V8 requires C++20; ensure MSVC gets /std:c++20 and updates __cplusplus (needed for v8config.h)
SET_TARGET_PROPERTIES(pdg PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
SET_TARGET_PROPERTIES(pdg PROPERTIES DEBUG_POSTFIX "-debug")
SET_TARGET_PROPERTIES(pdg PROPERTIES
	MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
	MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
)
IF(MSVC)
	TARGET_COMPILE_OPTIONS(pdg PRIVATE /std:c++20 /Zc:__cplusplus)
ENDIF()

target_compile_definitions(pdg PRIVATE
	PDG_PROJECT=PDG_PROJECT_NODE_APP
	PDG_COMPILING_FOR_JAVASCRIPT=1
	PDG_STANDALONE_NODE_APP=1
	PDG_LIBRARY=1
	PDG_NO_SLEEP=1
	PDG_INTERNAL_LIB=1
	PDG_NO_NETWORK=1
	$<$<CONFIG:Debug>:DEBUG=1>
	$<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>
)

# Set include directories for the target (modern CMake approach)
TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE
	${PDG_INCLUDE_DIRECTORIES}
	${OPENGL_INCLUDE_DIR}
	${PDG_PLATFORM_GLFW_INCLUDE_DIRS}
	${PDG_JAVASCRIPT_BINDINGS_INCLUDE_DIRECTORIES}
)
TARGET_INCLUDE_DIRECTORIES(pdg SYSTEM PRIVATE
	${PDG_SOURCE_DIR}/deps/node/deps/zlib
	${PDG_SOURCE_DIR}/deps/minizip
	${PDG_SOURCE_DIR}/deps
	${PDG_NODE_INCLUDE_DIRECTORIES}
)

# Add platform-specific include directories
IF( MACOSX )
	TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE ${PDG_SOURCE_DIR}/src/sys/macosx)
	IF(PDG_WITH_GLFW)
		TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE ${PDG_PLATFORM_GLFW_INCLUDE_DIRS})
	ENDIF()
	ENDIF( MACOSX )

IF( WIN32 )
	TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE
		${PDG_SOURCE_DIR}/src/sys/win32
		${PDG_PLATFORM_GLFW_INCLUDE_DIRS}
		${PDG_SOURCE_DIR}/deps/png
		${PDG_SOURCE_DIR}/deps/libjpeg-turbo/src
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( WIN32 )

# Add libjpeg-turbo include directories for Unix/Linux
IF( NOT MACOSX AND NOT WIN32 )
	TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE
		${PDG_SOURCE_DIR}/deps/png
		${JPEG_INCLUDE_DIRS}
	)
ENDIF( NOT MACOSX AND NOT WIN32 )

IF( USE_SPRITER )
	TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/spriterengine
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( USE_SPRITER )

IF( USE_CHIPMUNK )
	TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE ${PDG_SOURCE_DIR}/deps/chipmunk/include)
ENDIF( USE_CHIPMUNK )

# Add libtess2 include directories for polygon tessellation
TARGET_INCLUDE_DIRECTORIES(pdg PRIVATE ${PDG_SOURCE_DIR}/deps/libtess2/Include)

# Set link directories for the target (modern CMake approach)
TARGET_LINK_DIRECTORIES(pdg PRIVATE
    ${NODE_LINK_DIRS}
    ${GLFW_LINK_DIRS}
    ${CHIPMUNK_LINK_DIRS}
    ${LIBJPEG_LINK_DIRS}
)

# ============================================================================
# PDG Core Library (No JavaScript Bindings)
# ============================================================================
# Static library with all PDG C++ framework code

ADD_LIBRARY(pdg-lib STATIC
	${PDG_SOURCES}
	${PLATFORM_FILES}
	${SPRITER_FILES}
)

# Set compile definitions for pdg-lib (C++ only)
TARGET_COMPILE_DEFINITIONS(pdg-lib PRIVATE
	PDG_INTERNAL_LIB=1
	PDG_LIBRARY=1
	PDG_NO_SLEEP=1
	PDG_NO_NETWORK=1
	NDEBUG  # No debug code for performance testing
)

# Optimize pdg-lib for performance tests while preserving Debug runtime checks.
IF(MSVC)
	TARGET_COMPILE_OPTIONS(pdg-lib PRIVATE "$<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/GL>")
ELSE()
	# Keep IEEE NaN/infinity semantics: PDG and Chipmunk use both intentionally.
	TARGET_COMPILE_OPTIONS(pdg-lib PRIVATE -O3 -g0 -funroll-loops)
ENDIF()

# Set include directories for pdg-lib
TARGET_INCLUDE_DIRECTORIES(pdg-lib PUBLIC
	${PDG_INCLUDE_DIRECTORIES}
)

TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE
	${PDG_SOURCE_DIR}/deps/node/deps/zlib
	${PDG_SOURCE_DIR}/deps/minizip
	${PDG_SOURCE_DIR}/deps
	${OPENGL_INCLUDE_DIR}
	${PDG_PLATFORM_GLFW_INCLUDE_DIRS}
)

# Add platform-specific include directories
IF( MACOSX )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE ${PDG_SOURCE_DIR}/src/sys/macosx)
	IF(PDG_WITH_GLFW)
		TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE ${PDG_PLATFORM_GLFW_INCLUDE_DIRS})
	ENDIF()
	ENDIF( MACOSX )

IF( WIN32 )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE
		${PDG_SOURCE_DIR}/src/sys/win32
		${PDG_PLATFORM_GLFW_INCLUDE_DIRS}
		${PDG_SOURCE_DIR}/deps/png
		${PDG_SOURCE_DIR}/deps/libjpeg-turbo/src
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( WIN32 )

IF( NOT MACOSX AND NOT WIN32 )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE
		${PDG_SOURCE_DIR}/deps/png
		${JPEG_INCLUDE_DIRS}
	)
ENDIF()

IF( USE_SPRITER )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/spriterengine
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( USE_SPRITER )

IF( USE_CHIPMUNK )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE ${PDG_SOURCE_DIR}/deps/chipmunk/include)
ENDIF( USE_CHIPMUNK )

# Add libtess2 include directories
TARGET_INCLUDE_DIRECTORIES(pdg-lib PRIVATE ${PDG_SOURCE_DIR}/deps/libtess2/Include)

# Link pdg-lib dependencies (minizip, libtess2, zlib)
IF(WIN32)
	TARGET_LINK_LIBRARIES(pdg-lib PUBLIC
		libtess2_static
		minizip_static
		${PDG_NODE_RELEASE_DIR}/lib/zlib.lib
		${PDG_NODE_RELEASE_DIR}/lib/zlib_adler32_simd.lib
		${PDG_NODE_RELEASE_DIR}/lib/zlib_data_chunk_simd.lib
	)
ELSE()
	TARGET_LINK_LIBRARIES(pdg-lib PUBLIC
		libtess2_static
		minizip_static
		${PDG_NODE_STATIC_ZLIB_LIBS}
	)
ENDIF()

IF( MACOSX )
	IF(PDG_WITH_GLFW)
		TARGET_LINK_LIBRARIES ( pdg-lib PUBLIC glfw3 )
	ENDIF()
	ENDIF( MACOSX )

IF( WIN32 )
	SET_PROPERTY(TARGET pdg-lib PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	TARGET_COMPILE_DEFINITIONS(pdg-lib INTERFACE _ITERATOR_DEBUG_LEVEL=0)
	IF(PDG_WITH_GLFW)
		TARGET_LINK_LIBRARIES(pdg-lib PUBLIC "${GLFW_LINK_DIRS}/$<CONFIG>/glfw3.lib")
	ENDIF()
ENDIF( WIN32 )

IF( NOT MACOSX AND NOT WIN32 AND PDG_WITH_GLFW )
	TARGET_LINK_LIBRARIES(pdg-lib PUBLIC
		${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src/libglfw3.a
		${OPENGL_LIBRARIES} ${PDG_GLU_LIBRARY}
		Freetype::Freetype Fontconfig::Fontconfig dl pthread)
ENDIF()

# ============================================================================
# PDG Library - Debug Version (libpdgd.a)
# ============================================================================
# A debug version of pdg-lib with DEBUG=1 and full debug symbols

ADD_LIBRARY(pdg-lib-debug STATIC
	${PDG_SOURCES}
	${PLATFORM_FILES}
	${SPRITER_FILES}
)

# Set output name to libpdgd.a (debug suffix convention)
SET_TARGET_PROPERTIES(pdg-lib-debug PROPERTIES OUTPUT_NAME pdgd)

# Set compile definitions for debug library
TARGET_COMPILE_DEFINITIONS(pdg-lib-debug PRIVATE
	PDG_INTERNAL_LIB=1
	PDG_LIBRARY=1
	PDG_NO_SLEEP=1
	PDG_NO_NETWORK=1
	DEBUG=1  # Enable debug code
)

# Debug build flags: full debug symbols, no optimization
IF(MSVC)
	# Embed debug information in each object so parallel compiles do not contend
	# for a shared compiler PDB.
	TARGET_COMPILE_OPTIONS(pdg-lib-debug PRIVATE /Od /Z7)
ELSE()
	# GCC/Clang: No optimization, full debug info
	TARGET_COMPILE_OPTIONS(pdg-lib-debug PRIVATE -O0 -g3)
ENDIF()

# Set include directories for pdg-lib-debug (same as optimized version)
TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PUBLIC
	${PDG_INCLUDE_DIRECTORIES}
)

TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE
	${PDG_SOURCE_DIR}/deps/node/deps/zlib
	${PDG_SOURCE_DIR}/deps/minizip
	${PDG_SOURCE_DIR}/deps
	${OPENGL_INCLUDE_DIR}
	${PDG_PLATFORM_GLFW_INCLUDE_DIRS}
)

# Add platform-specific include directories
IF( MACOSX )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE ${PDG_SOURCE_DIR}/src/sys/macosx)
	IF(PDG_WITH_GLFW)
		TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE ${PDG_PLATFORM_GLFW_INCLUDE_DIRS})
	ENDIF()
	ENDIF( MACOSX )

IF( WIN32 )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE
		${PDG_SOURCE_DIR}/src/sys/win32
		${PDG_PLATFORM_GLFW_INCLUDE_DIRS}
		${PDG_SOURCE_DIR}/deps/png
		${PDG_SOURCE_DIR}/deps/libjpeg-turbo/src
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( WIN32 )

IF( NOT MACOSX AND NOT WIN32 )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE
		${PDG_SOURCE_DIR}/deps/png
		${JPEG_INCLUDE_DIRS}
	)
ENDIF()

IF( USE_SPRITER )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/spriterengine
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( USE_SPRITER )

IF( USE_CHIPMUNK )
	TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE ${PDG_SOURCE_DIR}/deps/chipmunk/include)
ENDIF( USE_CHIPMUNK )

# Add libtess2 include directories
TARGET_INCLUDE_DIRECTORIES(pdg-lib-debug PRIVATE ${PDG_SOURCE_DIR}/deps/libtess2/Include)

# Public headers contain feature-dependent class members (notably Sprite).
# External CMake consumers must compile those headers with the library's layout.
GET_DIRECTORY_PROPERTY(PDG_NATIVE_COMPILE_DEFINITIONS COMPILE_DEFINITIONS)
FOREACH(pdg_native_target pdg-lib pdg-lib-debug)
    # Legacy access gates also affect MSVC's decorated member names.
    TARGET_COMPILE_DEFINITIONS(${pdg_native_target} INTERFACE
        PDG_INTERNAL_LIB=1 PDG_NO_NETWORK=1 PDG_NO_SLEEP=1)
    IF(WIN32)
        TARGET_LINK_LIBRARIES(${pdg_native_target} PUBLIC
            imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv ${OPENGL_LIBRARIES})
    ENDIF()
    FOREACH(pdg_feature PDG_NO_GUI PDG_NO_SOUND)
        IF(pdg_feature IN_LIST PDG_NATIVE_COMPILE_DEFINITIONS)
            TARGET_COMPILE_DEFINITIONS(${pdg_native_target} INTERFACE ${pdg_feature})
        ENDIF()
    ENDFOREACH()
    IF(USE_CHIPMUNK)
        TARGET_COMPILE_DEFINITIONS(${pdg_native_target} INTERFACE
            "$<$<NOT:$<BOOL:$<TARGET_PROPERTY:PDG_DISABLE_CHIPMUNK_PHYSICS>>>:PDG_USE_CHIPMUNK_PHYSICS>")
        TARGET_INCLUDE_DIRECTORIES(${pdg_native_target} SYSTEM INTERFACE ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    ENDIF()
    IF(USE_SPRITER)
        TARGET_COMPILE_DEFINITIONS(${pdg_native_target} INTERFACE PDG_SPRITER_SUPPORT)
        TARGET_INCLUDE_DIRECTORIES(${pdg_native_target} SYSTEM INTERFACE
            ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2)
    ENDIF()
ENDFOREACH()

# Link pdg-lib-debug dependencies (same as optimized version)
IF(WIN32)
	TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC
		libtess2_static
		minizip_static
		${PDG_NODE_RELEASE_DIR}/lib/zlib.lib
		${PDG_NODE_RELEASE_DIR}/lib/zlib_adler32_simd.lib
		${PDG_NODE_RELEASE_DIR}/lib/zlib_data_chunk_simd.lib
	)
ELSE()
	TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC
		libtess2_static
		minizip_static
		${PDG_NODE_STATIC_ZLIB_LIBS}
	)
ENDIF()

IF( MACOSX )
	IF(PDG_WITH_GLFW)
		TARGET_LINK_LIBRARIES ( pdg-lib-debug PUBLIC glfw3 )
	ENDIF()
	ENDIF( MACOSX )

IF( WIN32 )
	SET_PROPERTY(TARGET pdg-lib-debug PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	TARGET_COMPILE_DEFINITIONS(pdg-lib-debug INTERFACE _ITERATOR_DEBUG_LEVEL=0)
	IF(PDG_WITH_GLFW)
		TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC "${GLFW_LINK_DIRS}/$<CONFIG>/glfw3.lib")
	ENDIF()
ENDIF( WIN32 )

IF( NOT MACOSX AND NOT WIN32 AND PDG_WITH_GLFW )
	TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC
		${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src/libglfw3.a
		${OPENGL_LIBRARIES} ${PDG_GLU_LIBRARY}
		Freetype::Freetype Fontconfig::Fontconfig dl pthread)
ENDIF()

# ============================================================================
# PDG Libraries - Build Both Versions
# ============================================================================
# Custom target to build both optimized and debug versions

ADD_CUSTOM_TARGET(pdg-libs
	DEPENDS pdg-lib pdg-lib-debug
	COMMENT "Building both optimized (libpdg-lib.a) and debug (libpdgd.a) versions of PDG library"
)

SET_SOURCE_FILES_PROPERTIES( 
	${MINIZIP_SRC}
	COMPILE_FLAGS "-DCASESENSITIVITYDEFAULT_NO -DNO_GZIP -DNOUNCRYPT -DNOCRYPT"
)

SET( APP_OUT_DIR ${CMAKE_CURRENT_BINARY_DIR} )

IF( MACOSX )
	SET( APP_OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/pdg.app/Contents/MacOS" )
	IF(PDG_WITH_GLFW)
		TARGET_LINK_LIBRARIES ( pdg glfw3 )
	ENDIF()
	IF(NOT PDG_HEADLESS)
		# Link OpenGL and other frameworks for macOS
		TARGET_LINK_LIBRARIES ( pdg 
			"-framework AppKit"
			"-framework CoreGraphics"
			"-framework AudioToolbox"
			"-framework CoreFoundation"
			"-framework Security"
			"-framework OpenGL"
			"-framework GLUT"
			"-framework IOKit"
		)
	ELSE()
		TARGET_LINK_LIBRARIES ( pdg
			"-framework AppKit"
			"-framework AudioToolbox"
			"-framework CoreFoundation"
			"-framework Security"
			"-framework IOKit"
		)
	ENDIF()
ENDIF( MACOSX )

IF( WIN32 )
	SET_TARGET_PROPERTIES(pdg PROPERTIES  COMPILE_DEFINITIONS_DEBUG _CONSOLE)
	SET_TARGET_PROPERTIES(pdg PROPERTIES  COMPILE_DEFINITIONS_RELEASE _CONSOLE) 
	SET(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /SUBSYSTEM:CONSOLE /NODEFAULTLIB:MSVCRT /LTCG /ignore:4049 /ignore:4217 /ignore:4218 /ignore:4219")
	SET(CMAKE_EXE_LINKER_FLAGS_DEBUG "${CMAKE_EXE_LINKER_FLAGS_DEBUG} /SUBSYSTEM:CONSOLE /NODEFAULTLIB:MSVCRT /ignore:4049 /ignore:4217 /ignore:4218 /ignore:4219")
	# Node is linked from its Release build in every configuration. Its static
	# runtime must also be used by the Debug executable and its in-tree archives.
	SET_PROPERTY(TARGET pdg PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
	IF(PDG_WITH_GLFW)
		TARGET_LINK_LIBRARIES ( pdg ${GLFW_LINK_DIRS}/Release/glfw3.lib strmiids imm32 psapi iphlpapi winmm ws2_32 user32 ${LIBJPEG_LINK_DIRS}/Release/jpeg-static.lib bcrypt advapi32 crypt32 userenv)
	ELSE()
		TARGET_LINK_LIBRARIES ( pdg strmiids imm32 psapi iphlpapi winmm ws2_32 user32 ${LIBJPEG_LINK_DIRS}/Release/jpeg-static.lib bcrypt advapi32 crypt32 userenv)
	ENDIF()
ENDIF( WIN32 )

IF( NOT MACOSX AND NOT WIN32 )
	IF(PDG_WITH_GLFW)
		TARGET_LINK_LIBRARIES(pdg
			${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src/libglfw3.a)
	ENDIF()
	IF(NOT PDG_HEADLESS)
		TARGET_LINK_LIBRARIES(pdg ${OPENGL_LIBRARIES} ${PDG_GLU_LIBRARY}
			Freetype::Freetype Fontconfig::Fontconfig dl pthread)
	ENDIF()
ENDIF()

SET( APP_JS_OUT_DIR "${APP_OUT_DIR}/lib/" )

IF( USE_CHIPMUNK )
	IF(WIN32)
		TARGET_LINK_LIBRARIES (pdg ${CHIPMUNK_LINK_DIRS}/Release/chipmunk.lib)
	ELSE()
		TARGET_LINK_LIBRARIES (pdg ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/chipmunk/src/libchipmunk.a)
	ENDIF()
ENDIF( USE_CHIPMUNK )

# Node separates the core implementation (node_base) from libnode's snapshot.
# Match upstream's whole-archive flags so builtin registrations survive linking.
IF( WIN32 )
	# Link Node.js library and its dependencies (built under out/Release/lib/)
	TARGET_LINK_LIBRARIES ( pdg
		${PDG_NODE_RELEASE_DIR}/lib/libnode.lib
		${PDG_NODE_RELEASE_DIR}/lib/node_base.lib
		${PDG_NODE_RELEASE_DIR}/lib/libffi.lib
		${PDG_NODE_RELEASE_DIR}/lib/liblief.lib
		${PDG_NODE_RELEASE_DIR}/lib/node_crates.lib
		ntdll
		# Rust std uses the Windows address-wait APIs through this SDK library.
		synchronization
		${PDG_NODE_RELEASE_DIR}/lib/libuv.lib
		${PDG_NODE_RELEASE_DIR}/lib/uvwasi.lib
		${PDG_NODE_RELEASE_DIR}/lib/icui18n.lib
		${PDG_NODE_RELEASE_DIR}/lib/icuucx.lib
		${PDG_NODE_RELEASE_DIR}/lib/icudata.lib
		${PDG_NODE_RELEASE_DIR}/lib/cares.lib
		${PDG_NODE_RELEASE_DIR}/lib/zlib.lib
		${PDG_NODE_RELEASE_DIR}/lib/nghttp2.lib
		${PDG_NODE_RELEASE_DIR}/lib/histogram.lib
		${PDG_NODE_RELEASE_DIR}/lib/llhttp.lib
		${PDG_NODE_RELEASE_DIR}/lib/openssl.lib
		${PDG_NODE_RELEASE_DIR}/lib/sqlite.lib
		${PDG_NODE_RELEASE_DIR}/lib/brotli.lib
		${PDG_NODE_RELEASE_DIR}/lib/ncrypto.lib
		${PDG_NODE_RELEASE_DIR}/lib/ncrypto_engine.lib
		${PDG_NODE_RELEASE_DIR}/lib/simdutf.lib
		${PDG_NODE_RELEASE_DIR}/lib/simdjson.lib
		${PDG_NODE_RELEASE_DIR}/lib/abseil.lib
		${PDG_NODE_RELEASE_DIR}/lib/highway.lib
		${PDG_NODE_RELEASE_DIR}/lib/ada.lib
		${PDG_NODE_RELEASE_DIR}/lib/merve.lib
		${PDG_NODE_RELEASE_DIR}/lib/crdtp.lib
		${PDG_NODE_RELEASE_DIR}/lib/nbytes.lib
		${PDG_NODE_RELEASE_DIR}/lib/v8_zlib.lib
		${PDG_NODE_RELEASE_DIR}/lib/zlib_adler32_simd.lib
		${PDG_NODE_RELEASE_DIR}/lib/zlib_data_chunk_simd.lib
		# V8 libraries
		${PDG_NODE_RELEASE_DIR}/lib/v8_base_without_compiler.lib
		${PDG_NODE_RELEASE_DIR}/lib/v8_compiler.lib
		${PDG_NODE_RELEASE_DIR}/lib/v8_initializers.lib
		${PDG_NODE_RELEASE_DIR}/lib/v8_libbase.lib
		${PDG_NODE_RELEASE_DIR}/lib/v8_libplatform.lib
		${PDG_NODE_RELEASE_DIR}/lib/v8_snapshot.lib
		${PDG_NODE_RELEASE_DIR}/lib/zstd.lib
		minizip_static
		libtess2_static
		${PLATFORM_LIBS} ${OPENGL_LIBRARIES}
	)
	TARGET_LINK_OPTIONS(pdg PRIVATE
		"/WHOLEARCHIVE:${PDG_NODE_RELEASE_DIR}/lib/node_base.lib"
		"/WHOLEARCHIVE:${PDG_NODE_RELEASE_DIR}/lib/v8_base_without_compiler.lib")
ELSE (WIN32)
    # non-windows platforms
	IF( MACOSX )
		TARGET_LINK_OPTIONS(pdg PRIVATE
			"-Wl,-force_load,${PDG_NODE_RELEASE_DIR}/libnode_base.a"
			"-Wl,-force_load,${PDG_NODE_RELEASE_DIR}/libv8_base_without_compiler.a")
		TARGET_LINK_LIBRARIES ( pdg
			${PDG_NODE_NONWIN_LIBS}
			minizip_static
			libtess2_static
		)
	ELSE()
		TARGET_LINK_LIBRARIES ( pdg
			"-Wl,--start-group"
			"-Wl,--whole-archive"
			${PDG_NODE_RELEASE_DIR}/libnode_base.a
			${PDG_NODE_RELEASE_DIR}/libv8_base_without_compiler.a
			"-Wl,--no-whole-archive"
			${PDG_NODE_NONWIN_LIBS}
			"-Wl,--end-group"
			minizip_static
			libtess2_static
		)
	ENDIF()
	# Node/V8 uses libatomic on Linux.
	IF(CMAKE_SYSTEM_NAME STREQUAL "Linux")
		TARGET_LINK_LIBRARIES(pdg atomic)
	ENDIF()
	# Add libjpeg-turbo for Unix/Linux platforms
	IF( NOT MACOSX )
		TARGET_LINK_LIBRARIES ( pdg ${PDG_SYSTEM_JPEG_LIBRARY} )
	ENDIF( NOT MACOSX )
ENDIF(WIN32)


IF(CAN_BUILD_INTERFACES)
	IF(WIN32)
		SET(GEN_SCRIPT_INTERFACE_CMD ${CMAKE_COMMAND} -E env "BCPP_EXE=${BCPP_EXECUTABLE}" powershell -NoProfile -ExecutionPolicy Bypass -File "${CMAKE_SOURCE_DIR}/tools/gen-script-interface.ps1")
	ELSE()
		SET(GEN_SCRIPT_INTERFACE_CMD "${CMAKE_SOURCE_DIR}/tools/gen-script-interface.sh")
	ENDIF()

	FIND_PROGRAM(PDG_METADATA_NODE NAMES node node.exe HINTS "${PDG_SOURCE_DIR}/tools")
	IF(NOT PDG_METADATA_NODE)
		MESSAGE(FATAL_ERROR "Node is required to generate interface metadata")
	ENDIF()
	FILE(GLOB_RECURSE PDG_METADATA_INPUTS CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/*.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/*.inc"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/emscripten/*.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/emscripten/*.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/js/*.js"
	)
	LIST(REMOVE_ITEM PDG_METADATA_INPUTS "${CMAKE_CURRENT_SOURCE_DIR}/js/interface_metadata_data.js")
	ADD_CUSTOM_COMMAND(OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/js/interface_metadata_data.js"
		COMMAND ${PDG_METADATA_NODE} "${PDG_SOURCE_DIR}/tools/build-interface-metadata.js"
		DEPENDS ${PDG_METADATA_INPUTS}
			"${PDG_SOURCE_DIR}/tools/build-interface-metadata.js"
			"${PDG_SOURCE_DIR}/tools/animation-recorder.js"
			"${PDG_SOURCE_DIR}/tools/animation-operations-inventory.json"
            "${PDG_SOURCE_DIR}/tools/troupe-actions.json"
			"${PDG_SOURCE_DIR}/tools/interface-metadata-source.js"
			"${PDG_SOURCE_DIR}/tools/interface-metadata-macros.h"
			"${PDG_SOURCE_DIR}/tools/api-contracts.js"
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/pdg.js"
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_js_classes.cpp"
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_script_macros.h"
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_js_macros.h"
			"${PDG_SOURCE_DIR}/deps/node/deps/acorn/acorn/dist/acorn.js"
			"${PDG_SOURCE_DIR}/VERSION"
	)
    FILE(GLOB PDG_WS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/js/vendor/ws/lib/*.js")
    ADD_CUSTOM_COMMAND(OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/js/net_ws_bundle.js"
        COMMAND ${PDG_METADATA_NODE} "${PDG_SOURCE_DIR}/tools/bundle-websocket.js"
        DEPENDS ${PDG_WS_SOURCES} "${CMAKE_CURRENT_SOURCE_DIR}/js/vendor/ws/index.js"
            "${CMAKE_CURRENT_SOURCE_DIR}/js/vendor/ws/LICENSE" "${PDG_SOURCE_DIR}/tools/bundle-websocket.js"
    )
	INCLUDE("${PDG_SOURCE_DIR}/cmake/JavaScriptSources.cmake")

	SET( JS_NATIVE_FILES
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/node/pdg_natives.h"
	)

	IF(CAN_BUILD_JSC_INTERFACES)
		LIST(APPEND JS_NATIVE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/bindings/jsc-ios/pdg_natives.h")
	ENDIF(CAN_BUILD_JSC_INTERFACES)

	# custom command for building the pdg_natives.h file(s)
	# should only need to run when the .js files in src/js/ change
	# (Node and jsc-ios must be separate OUTPUT rules — each COMMAND only writes one file.)
	ADD_CUSTOM_COMMAND(OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/bindings/node/pdg_natives.h"
		COMMAND ${PDG_PYTHON3} "${PDG_SOURCE_DIR}/tools/js2c.py" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/node/pdg_natives.h" ${JS_FILES} ${JS_NODE_FILES}
		DEPENDS ${JS_FILES} ${JS_NODE_FILES} "${PDG_SOURCE_DIR}/tools/js2c.py" "${PDG_SOURCE_DIR}/cmake/JavaScriptSources.cmake"
	)

	IF(CAN_BUILD_JSC_INTERFACES)
		ADD_CUSTOM_COMMAND(OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/bindings/jsc-ios/pdg_natives.h"
			COMMAND ${PDG_PYTHON3} "${PDG_SOURCE_DIR}/tools/js2c.py" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/jsc-ios/pdg_natives.h" ${JS_JSC_SHARED_FILES} ${JS_JSC_IOS_FILES}
			DEPENDS ${JS_JSC_SHARED_FILES} ${JS_JSC_IOS_FILES} "${PDG_SOURCE_DIR}/tools/js2c.py" "${PDG_SOURCE_DIR}/cmake/JavaScriptSources.cmake"
		)
	ENDIF(CAN_BUILD_JSC_INTERFACES)
	ADD_CUSTOM_TARGET(pdg_js2native ALL DEPENDS ${JS_NATIVE_FILES}) 

	SET( COMMON_BINDING_SRC
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/pdg_script_interface.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/pdg_script_impl.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/pdg_script_impl.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/physics_bindings.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/cp_arbiter.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/cp_constraint.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/cp_space.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/collider.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/physics_body.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/joint.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/core_bindings.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/config_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/log_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/event_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/event_emitter.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/timer_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/data_bindings.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/file_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/mem_block.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/resource_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/serializer.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/serializable.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/deserializer.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/graphics_bindings.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/graphics_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/image.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/port.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/spline.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/polygon.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/drawing.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/element_ref.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/font.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/attributes.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/animated_attributes.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_bindings.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animated.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_helper.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_script.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/scene.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/camera.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/bone.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/part.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/particle.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/particle_emitter.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/sprite.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/sprite_layer.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/tile_layer.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/audio/audio_bindings.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/audio/sound_manager.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/audio/sound.cpp"
	)
	
	# Add macro files as dependencies for binding generation
	# These are the main macro files that are included by multiple binding files
	SET( BINDING_MACRO_FILES
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/physics_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/physics_object_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/core_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/core_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/data_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/data_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/graphics_impl_macros.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/attributes_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/graphics_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/layer_lifecycle_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_macros.h"
	)
	
	# Create a more targeted dependency approach
	# Only add macro files as dependencies to the main script implementation files
	# that actually include them, rather than to all binding files
	SET( SCRIPT_IMPL_MACRO_DEPS
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/core_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/data_impl_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_impl_macros.h"
	)
	SET( BINDING_SCRIPT_DIRS
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8"
	)
	IF(CAN_BUILD_JSC_INTERFACES)
		LIST(APPEND BINDING_SCRIPT_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc")
	ENDIF()
	SET( BINDING_SCRIPT_SUBDIRS
		"physics"
		"core"
		"data"
		"graphics"
		"audio"
		"animation"
	)
	# custom command for building the script interfaces files common to all languages
	# should only need to run when the files in src/bindings/common/ change
	# to add a new language, setup a new BINDING_SCRIPT_DIR above and
	# implement the various macros and supporting files
	FOREACH(dir ${BINDING_SCRIPT_DIRS})
		FOREACH(subdir ${BINDING_SCRIPT_SUBDIRS})
			ADD_CUSTOM_COMMAND(OUTPUT "${dir}/${subdir}/.dir"
				COMMAND ${CMAKE_COMMAND} -E make_directory "${dir}/${subdir}"
				COMMAND ${CMAKE_COMMAND} -E touch "${dir}/${subdir}/.dir"
			)
		ENDFOREACH(subdir)
	ENDFOREACH(dir)
	
	FOREACH(srcfile ${COMMON_BINDING_SRC}) 
		GET_FILENAME_COMPONENT( filename "${srcfile}" NAME )
		GET_FILENAME_COMPONENT( dirname "${srcfile}" DIRECTORY )
		GET_FILENAME_COMPONENT( parentdir "${dirname}" NAME )
		
		# Determine output directory based on source file location
		IF( "${parentdir}" IN_LIST BINDING_SCRIPT_SUBDIRS )
			SET( outdir "${parentdir}" )
		ELSE()
			SET( outdir "." )
		ENDIF()
		
		# Determine which macro dependencies to add based on the source file
		SET( macro_deps "" )
		IF( "${filename}" STREQUAL "pdg_script_impl.cpp" )
			SET( macro_deps ${SCRIPT_IMPL_MACRO_DEPS} )
		ELSEIF( "${filename}" STREQUAL "image.cpp" )
			SET( macro_deps "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/graphics_impl_macros.h" )
        ELSEIF( "${parentdir}" STREQUAL "audio" )
            SET( macro_deps
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_macros.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_impl_macros.h"
            )
        ELSEIF( "${parentdir}" STREQUAL "graphics" )
            SET( macro_deps
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/graphics_macros.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/graphics/attributes_impl_macros.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_macros.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_impl_macros.h"
            )
		ELSEIF( "${parentdir}" STREQUAL "physics" )
			SET( macro_deps
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/physics_impl_macros.h"
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/physics/physics_object_impl_macros.h"
            )
		ELSEIF( "${parentdir}" STREQUAL "core" )
			SET( macro_deps "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/core_impl_macros.h" )
		ELSEIF( "${parentdir}" STREQUAL "data" )
			SET( macro_deps "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/data_impl_macros.h" )
		ELSEIF( "${parentdir}" STREQUAL "animation" )
			SET( macro_deps 
                "${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_recorder_body.inc"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/animation/animation_impl_macros.h"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/core/core_impl_macros.h"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/data/data_impl_macros.h"
			)
		ENDIF()
		
		# Generate for V8
		SET( outfile "${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/${outdir}/${filename}" )
		LIST(APPEND interface_outfiles ${outfile}) 
		ADD_CUSTOM_COMMAND(OUTPUT "${outfile}"
			COMMAND ${GEN_SCRIPT_INTERFACE_CMD} "javascript/v8" "${srcfile}" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/${outdir}" "./" "${filename}"
			DEPENDS "${srcfile}" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_script_macros.h" 
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/binding_groups.h"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/physics/.dir" 
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/core/.dir"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/data/.dir"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/graphics/.dir"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/audio/.dir"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/animation/.dir"
				${macro_deps}
		) 
		IF(CAN_BUILD_JSC_INTERFACES)
			# Generate for JSC
			SET( outfile "${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/${outdir}/${filename}" )
			LIST(APPEND interface_outfiles ${outfile})
			ADD_CUSTOM_COMMAND(OUTPUT "${outfile}"
				COMMAND ${GEN_SCRIPT_INTERFACE_CMD} "javascript/jsc" "${srcfile}" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/${outdir}" "./" "${filename}"
				DEPENDS "${srcfile}" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/jsc/pdg_script_macros.h"
					"${CMAKE_CURRENT_SOURCE_DIR}/bindings/common/binding_groups.h"
					"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/physics/.dir"
					"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/core/.dir"
					"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/data/.dir"
					"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/graphics/.dir"
					"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/audio/.dir"
					"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/animation/.dir"
					${macro_deps}
			)
		ENDIF()
	ENDFOREACH(srcfile)
	ADD_CUSTOM_TARGET(pdg_common_interfaces ALL DEPENDS ${interface_outfiles})

	SET( V8_BINDING_SRC
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_js_classes.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_js_macros.h"
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_script_macros.h"
	)
	SET( V8_INTERFACES_SRC
		"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8/pdg_interfaces.cpp"
	)
	# custom command for building the v8 version of the pdg_interfaces.cpp file
	# should only need to run when the pdg_js_classes.cpp file in src/bindings/javascript/v8/ change
	ADD_CUSTOM_COMMAND(OUTPUT ${V8_INTERFACES_SRC}
		COMMAND ${GEN_SCRIPT_INTERFACE_CMD}
			"javascript/v8" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/v8/pdg_js_classes.cpp" 
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/v8" "./"
			"pdg_interfaces.cpp"
		DEPENDS ${V8_BINDING_SRC}
	)
	ADD_CUSTOM_TARGET(pdg_v8_interfaces ALL DEPENDS ${V8_INTERFACES_SRC})

	IF(CAN_BUILD_JSC_INTERFACES)
		SET( JSC_BINDING_SRC
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/jsc/pdg_js_classes.cpp"
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/jsc/pdg_script_macros.h"
		)
		SET( JSC_INTERFACES_SRC
			"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc/pdg_interfaces.cpp"
		)
		# custom command for building the JavaScriptCore version of the pdg_interfaces.cpp file
		# should only need to run when the pdg_js_classes.cpp file in src/bindings/javascript/jsc/ changes
		ADD_CUSTOM_COMMAND(OUTPUT ${JSC_INTERFACES_SRC}
			COMMAND ${GEN_SCRIPT_INTERFACE_CMD}
				"javascript/jsc" "${CMAKE_CURRENT_SOURCE_DIR}/bindings/javascript/jsc/pdg_js_classes.cpp"
				"${CMAKE_CURRENT_SOURCE_DIR}/bindings/generated/jsc" "./"
				"pdg_interfaces.cpp"
			DEPENDS ${JSC_BINDING_SRC}
		)
		ADD_CUSTOM_TARGET(pdg_jsc_interfaces ALL DEPENDS ${JSC_INTERFACES_SRC})
		ADD_DEPENDENCIES(pdg pdg_jsc_interfaces)
	ENDIF()

	ADD_DEPENDENCIES(pdg pdg_common_interfaces pdg_js2native pdg_v8_interfaces)
ENDIF(CAN_BUILD_INTERFACES)

# Native libraries need physics linkage even when binding generation is disabled.
IF(NOT MACOSX AND NOT WIN32)
	FIND_PACKAGE(JPEG REQUIRED)
	FIND_PACKAGE(ZLIB REQUIRED)
	TARGET_LINK_LIBRARIES(pdg-lib PUBLIC JPEG::JPEG ZLIB::ZLIB)
	TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC JPEG::JPEG ZLIB::ZLIB)
ENDIF()
IF(WIN32)
	TARGET_LINK_LIBRARIES(pdg-lib PUBLIC ${PDG_LIBJPEG_LIBRARY})
	TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC ${PDG_LIBJPEG_LIBRARY})
ENDIF()
IF( USE_CHIPMUNK )
	IF(WIN32)
		TARGET_LINK_LIBRARIES (pdg-lib PUBLIC ${PDG_CHIPMUNK_LIBRARY})
		TARGET_LINK_LIBRARIES (pdg-lib-debug PUBLIC ${PDG_CHIPMUNK_LIBRARY})
	ELSE()
		TARGET_LINK_LIBRARIES (pdg-lib PUBLIC ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/chipmunk/src/libchipmunk.a)
		TARGET_LINK_LIBRARIES (pdg-lib-debug PUBLIC ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/chipmunk/src/libchipmunk.a)
	ENDIF()
ENDIF( USE_CHIPMUNK )

IF(NOT PDG_HEADLESS)
# ============================================================================
# PDG Bunnymark Performance Test Executable
# ============================================================================
# A standalone C++ benchmark that doesn't require Node.js or V8 bindings

ADD_EXECUTABLE(bunnymark WIN32 MACOSX_BUNDLE
	../test/perf_tests/cpp-bunnymark/bunnymark.cpp
	../test/perf_tests/quick.cpp
	sys/unix/main-unix.cpp
)

# The shared JSON header is needed even when Spriter support is disabled.
TARGET_INCLUDE_DIRECTORIES(bunnymark SYSTEM PRIVATE
	${PDG_SOURCE_DIR}/deps
)

# Bunnymark uses the pure C++ pdg-lib (no JavaScript bindings)
TARGET_COMPILE_DEFINITIONS(bunnymark PRIVATE 
	PDG_INTERNAL_LIB=1
	PDG_PROJECT=PDG_PROJECT_C_ONLY_APP
	NDEBUG  # Disable assertions for performance testing
)

# Force Release build optimizations for performance tests.
IF(MSVC)
	# MSVC: Maximum optimization, inline expansion, favor speed
	TARGET_COMPILE_OPTIONS(bunnymark PRIVATE "$<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/GL>")
	TARGET_LINK_OPTIONS(bunnymark PRIVATE /LTCG /DEBUG:NONE)  # Link-time code generation
ELSE()
	# GCC/Clang: Maximum optimization, no debug symbols, aggressive optimizations
	TARGET_COMPILE_OPTIONS(bunnymark PRIVATE -O3 -g0 -funroll-loops)
ENDIF()

# Set include directories for bunnymark
TARGET_INCLUDE_DIRECTORIES(bunnymark PRIVATE
	${PDG_SOURCE_DIR}/src/inc 
	${PDG_SOURCE_DIR}/src/sys
	${PDG_SOURCE_DIR}/deps
	${OPENGL_INCLUDE_DIR}
)

# Add platform-specific include directories
IF( MACOSX )
	TARGET_INCLUDE_DIRECTORIES(bunnymark PRIVATE ${PDG_SOURCE_DIR}/src/sys/macosx)
	IF( USE_GLFW_MAC ) 
		TARGET_INCLUDE_DIRECTORIES(bunnymark PRIVATE ${PDG_SOURCE_DIR}/deps/glfw/include)
	ENDIF( USE_GLFW_MAC )
ENDIF( MACOSX )

IF( WIN32 )
	TARGET_INCLUDE_DIRECTORIES(bunnymark PRIVATE
		${PDG_SOURCE_DIR}/src/sys/win32
		${PDG_SOURCE_DIR}/deps/glfw/include
		${PDG_SOURCE_DIR}/deps/png
		${PDG_SOURCE_DIR}/deps/libjpeg-turbo/src
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( WIN32 )

# Add libtess2 include directories
TARGET_INCLUDE_DIRECTORIES(bunnymark PRIVATE ${PDG_SOURCE_DIR}/deps/libtess2/Include)

# Add Spriter include directories if enabled
IF( USE_SPRITER )
	TARGET_INCLUDE_DIRECTORIES(bunnymark PRIVATE
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/spriterengine
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( USE_SPRITER )

# Add Chipmunk include directories if enabled
IF( USE_CHIPMUNK )
	TARGET_INCLUDE_DIRECTORIES(bunnymark PRIVATE ${PDG_SOURCE_DIR}/deps/chipmunk/include)
ENDIF( USE_CHIPMUNK )

# Set link directories for bunnymark
TARGET_LINK_DIRECTORIES(bunnymark PRIVATE
	${NODE_LINK_DIRS}
	${GLFW_LINK_DIRS}
	${CHIPMUNK_LINK_DIRS}
)

# Link against pdg-lib and platform frameworks (no Node.js, no V8)
IF( MACOSX )
	TARGET_LINK_LIBRARIES ( bunnymark 
		pdg-lib
		"-framework AppKit"
		"-framework CoreGraphics"
		"-framework AudioToolbox"
		"-framework CoreFoundation"
		"-framework Security"
		"-framework OpenGL"
		"-framework GLUT"
		"-framework IOKit"
		${OPENGL_LIBRARIES}
	)
ENDIF( MACOSX )

IF( WIN32 )
	SET_PROPERTY(TARGET bunnymark PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	TARGET_LINK_LIBRARIES ( bunnymark pdg-lib imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv ${OPENGL_LIBRARIES})
ENDIF( WIN32 )

IF( NOT MACOSX AND NOT WIN32 )
	TARGET_LINK_LIBRARIES(bunnymark pdg-lib)
ENDIF()

# ============================================================================
# PDG PDGMark Performance Test Executable
# ============================================================================
# A standalone C++ benchmark that tests multiple aspects of 2D rendering

ADD_EXECUTABLE(pdgmark WIN32 MACOSX_BUNDLE
	../test/perf_tests/cpp-pdgmark/pdgmark.cpp
	../test/perf_tests/quick.cpp
	sys/unix/main-unix.cpp
)

TARGET_INCLUDE_DIRECTORIES(pdgmark SYSTEM PRIVATE
	${PDG_SOURCE_DIR}/deps
)

# PDGMark uses the pure C++ pdg-lib (no JavaScript bindings)
TARGET_COMPILE_DEFINITIONS(pdgmark PRIVATE 
	PDG_INTERNAL_LIB=1
	PDG_PROJECT=PDG_PROJECT_C_ONLY_APP
	NDEBUG  # Disable assertions for performance testing
)

# Force Release build optimizations for performance tests.
IF(MSVC)
	# MSVC: Maximum optimization, inline expansion, favor speed
	TARGET_COMPILE_OPTIONS(pdgmark PRIVATE "$<$<NOT:$<CONFIG:Debug>>:/O2;/Oi;/Ot;/GL>")
	TARGET_LINK_OPTIONS(pdgmark PRIVATE /LTCG /DEBUG:NONE)  # Link-time code generation
ELSE()
	# GCC/Clang: Maximum optimization, no debug symbols, aggressive optimizations
	TARGET_COMPILE_OPTIONS(pdgmark PRIVATE -O3 -g0 -funroll-loops)
ENDIF()

# Set include directories for pdgmark
TARGET_INCLUDE_DIRECTORIES(pdgmark PRIVATE
	${PDG_SOURCE_DIR}/src/inc 
	${PDG_SOURCE_DIR}/src/sys
	${PDG_SOURCE_DIR}/deps
	${OPENGL_INCLUDE_DIR}
)

# Add platform-specific include directories
IF( MACOSX )
	TARGET_INCLUDE_DIRECTORIES(pdgmark PRIVATE ${PDG_SOURCE_DIR}/src/sys/macosx)
	IF( USE_GLFW_MAC ) 
		TARGET_INCLUDE_DIRECTORIES(pdgmark PRIVATE ${PDG_SOURCE_DIR}/deps/glfw/include)
	ENDIF( USE_GLFW_MAC )
ENDIF( MACOSX )

IF( WIN32 )
	TARGET_INCLUDE_DIRECTORIES(pdgmark PRIVATE
		${PDG_SOURCE_DIR}/src/sys/win32
		${PDG_SOURCE_DIR}/deps/glfw/include
		${PDG_SOURCE_DIR}/deps/png
		${PDG_SOURCE_DIR}/deps/libjpeg-turbo/src
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( WIN32 )

# Add libtess2 include directories
TARGET_INCLUDE_DIRECTORIES(pdgmark PRIVATE ${PDG_SOURCE_DIR}/deps/libtess2/Include)

# Add Spriter include directories if enabled
IF( USE_SPRITER )
	TARGET_INCLUDE_DIRECTORIES(pdgmark PRIVATE
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/spriterengine
		${PDG_SOURCE_DIR}/deps/SpriterPlusPlus/tinyxml2
		${PDG_SOURCE_DIR}/deps
	)
ENDIF( USE_SPRITER )

# Add Chipmunk include directories if enabled
IF( USE_CHIPMUNK )
	TARGET_INCLUDE_DIRECTORIES(pdgmark PRIVATE ${PDG_SOURCE_DIR}/deps/chipmunk/include)
ENDIF( USE_CHIPMUNK )

# Set link directories for pdgmark
TARGET_LINK_DIRECTORIES(pdgmark PRIVATE
	${NODE_LINK_DIRS}
	${GLFW_LINK_DIRS}
	${CHIPMUNK_LINK_DIRS}
)

# Link against pdg-lib and platform frameworks (no Node.js, no V8)
IF( MACOSX )
	TARGET_LINK_LIBRARIES ( pdgmark 
		pdg-lib
		"-framework AppKit"
		"-framework CoreGraphics"
		"-framework AudioToolbox"
		"-framework CoreFoundation"
		"-framework Security"
		"-framework OpenGL"
		"-framework GLUT"
		"-framework IOKit"
		${OPENGL_LIBRARIES}
	)
ENDIF( MACOSX )

IF( WIN32 )
	SET_PROPERTY(TARGET pdgmark PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	TARGET_LINK_LIBRARIES ( pdgmark pdg-lib imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv ${OPENGL_LIBRARIES})
ENDIF( WIN32 ) 

IF( NOT MACOSX AND NOT WIN32 )
	TARGET_LINK_LIBRARIES(pdgmark pdg-lib)
ENDIF()

# ============================================================================
# PDG C++ App Framework Control Gallery
# ============================================================================
# Interactive draw/behavior test. It is intentionally not registered with
# CTest because it remains open for visual inspection and mouse interaction.

IF(BUILD_TESTING)
	ADD_EXECUTABLE(pdg-app-control-gallery WIN32 MACOSX_BUNDLE
		../test/cxx/app-control-gallery.cpp
		../test/data/wood-brass-button.png
		sys/unix/main-unix.cpp
		app/Application.cpp
		app/ControlAttributes.cpp
		app/Controller.cpp
		app/Dialog.cpp
		app/View.cpp
		app/Observer.cpp
		app/Button.cpp
		app/Checkbox.cpp
		app/RadioButton.cpp
		app/Scrollbar.cpp
		app/ScrollingView.cpp
		app/ListBox.cpp
		app/PopupMenu.cpp
		app/EditText.cpp
		app/MessageView.cpp
		app/MessageDialog.cpp
	)
	SET_SOURCE_FILES_PROPERTIES(../test/data/wood-brass-button.png PROPERTIES
		MACOSX_PACKAGE_LOCATION Resources
	)

	TARGET_COMPILE_DEFINITIONS(pdg-app-control-gallery PRIVATE
		PDG_INTERNAL_LIB=1
		PDG_PROJECT=PDG_PROJECT_C_ONLY_APP
		DEBUG=1
	)

	TARGET_INCLUDE_DIRECTORIES(pdg-app-control-gallery PRIVATE
		${PDG_SOURCE_DIR}/src/inc
		${PDG_SOURCE_DIR}/src/sys
		${PDG_SOURCE_DIR}/src/app
		${PDG_SOURCE_DIR}/deps
		${OPENGL_INCLUDE_DIR}
	)

	IF(USE_CHIPMUNK)
		TARGET_INCLUDE_DIRECTORIES(pdg-app-control-gallery PRIVATE
			${PDG_SOURCE_DIR}/deps/chipmunk/include
		)
	ENDIF()

	TARGET_LINK_DIRECTORIES(pdg-app-control-gallery PRIVATE
		${GLFW_LINK_DIRS}
		${CHIPMUNK_LINK_DIRS}
	)

	IF(MACOSX)
		TARGET_INCLUDE_DIRECTORIES(pdg-app-control-gallery PRIVATE
			${PDG_SOURCE_DIR}/src/sys/macosx
		)
		TARGET_LINK_LIBRARIES(pdg-app-control-gallery
			pdg-lib-debug
			"-framework AppKit"
			"-framework CoreGraphics"
			"-framework AudioToolbox"
			"-framework CoreFoundation"
			"-framework Security"
			"-framework OpenGL"
			"-framework GLUT"
			"-framework IOKit"
			${OPENGL_LIBRARIES}
		)
	ELSEIF(WIN32)
		SET_PROPERTY(TARGET pdg-app-control-gallery PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
		TARGET_INCLUDE_DIRECTORIES(pdg-app-control-gallery PRIVATE
			${PDG_SOURCE_DIR}/src/sys/win32
			${PDG_SOURCE_DIR}/deps/glfw/include
		)
		TARGET_LINK_LIBRARIES(pdg-app-control-gallery pdg-lib-debug
			imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv
			${OPENGL_LIBRARIES})
	ELSE()
		TARGET_LINK_LIBRARIES(pdg-app-control-gallery pdg-lib-debug
			${OPENGL_LIBRARIES} dl pthread)
	ENDIF()
ENDIF()
ENDIF()

# Deterministic Spriter acceptance tests share this directory's feature flags
# with the library, including GUI/headless and optional Chipmunk class layouts.
IF(BUILD_TESTING AND USE_SPRITER)
    ADD_EXECUTABLE(pdg-spriter-playback-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-spriter-playback.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-spriter-playback-tests PRIVATE
        PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
    TARGET_INCLUDE_DIRECTORIES(pdg-spriter-playback-tests PRIVATE
        ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps
        ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    TARGET_LINK_DIRECTORIES(pdg-spriter-playback-tests PRIVATE
        ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
    TARGET_LINK_LIBRARIES(pdg-spriter-playback-tests PRIVATE pdg-lib-debug)
    IF(MACOSX)
        TARGET_LINK_LIBRARIES(pdg-spriter-playback-tests PRIVATE
            "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
            "-framework CoreFoundation" "-framework Security" "-framework IOKit")
        IF(NOT PDG_HEADLESS)
            TARGET_LINK_LIBRARIES(pdg-spriter-playback-tests PRIVATE
                "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ENDIF()
    ELSEIF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-spriter-playback-tests PRIVATE
            imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv
            ${OPENGL_LIBRARIES})
    ELSE()
        TARGET_LINK_LIBRARIES(pdg-spriter-playback-tests PRIVATE ${OPENGL_LIBRARIES} dl pthread)
    ENDIF()
    PDG_ADD_TEST(NAME pdg-spriter-playback COMMAND pdg-spriter-playback-tests
        ${PDG_SOURCE_DIR}/test/data/spriter-regression/playback.scml)
ENDIF()

# Owner lifecycle and serialized state must also run with USE_SPRITER=OFF.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-physics-owners-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-physics-owners.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-physics-owners-tests PRIVATE
        PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
    TARGET_INCLUDE_DIRECTORIES(pdg-physics-owners-tests PRIVATE
        ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps
        ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    TARGET_LINK_DIRECTORIES(pdg-physics-owners-tests PRIVATE
        ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
    TARGET_LINK_LIBRARIES(pdg-physics-owners-tests PRIVATE pdg-lib-debug)
    IF(MACOSX)
        TARGET_LINK_LIBRARIES(pdg-physics-owners-tests PRIVATE
            "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
            "-framework CoreFoundation" "-framework Security" "-framework IOKit")
        IF(NOT PDG_HEADLESS)
            TARGET_LINK_LIBRARIES(pdg-physics-owners-tests PRIVATE
                "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ENDIF()
    ELSEIF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-physics-owners-tests PRIVATE
            imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv
            ${OPENGL_LIBRARIES})
    ELSE()
        TARGET_LINK_LIBRARIES(pdg-physics-owners-tests PRIVATE ${OPENGL_LIBRARIES} dl pthread)
    ENDIF()
    PDG_ADD_TEST(NAME pdg-physics-owners COMMAND pdg-physics-owners-tests)
ENDIF()

# Standard-library replacements retain engine and binary format behavior.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-standard-library-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-standard-library.cpp
        bindings/javascript/memblock.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-standard-library-tests PRIVATE
        PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
    TARGET_INCLUDE_DIRECTORIES(pdg-standard-library-tests PRIVATE
        ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/src/bindings/javascript ${PDG_SOURCE_DIR}/deps
        ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    TARGET_LINK_DIRECTORIES(pdg-standard-library-tests PRIVATE
        ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
    TARGET_LINK_LIBRARIES(pdg-standard-library-tests PRIVATE pdg-lib-debug)
    IF(MACOSX)
        TARGET_LINK_LIBRARIES(pdg-standard-library-tests PRIVATE
            "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
            "-framework CoreFoundation" "-framework Security" "-framework IOKit")
        IF(NOT PDG_HEADLESS)
            TARGET_LINK_LIBRARIES(pdg-standard-library-tests PRIVATE
                "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ENDIF()
    ELSEIF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-standard-library-tests PRIVATE
            imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv
            ${OPENGL_LIBRARIES})
    ELSE()
        TARGET_LINK_LIBRARIES(pdg-standard-library-tests PRIVATE ${OPENGL_LIBRARIES} dl pthread)
    ENDIF()
    PDG_ADD_TEST(NAME pdg-standard-library COMMAND pdg-standard-library-tests)
    SET_TESTS_PROPERTIES(pdg-standard-library PROPERTIES TIMEOUT 30)
ENDIF()

IF(WIN32)
    TARGET_LINK_LIBRARIES(pdg-lib PUBLIC xaudio2 mfplat mfreadwrite mfuuid ole32 propsys)
    TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC xaudio2 mfplat mfreadwrite mfuuid ole32 propsys)
    IF(TARGET pdg)
        TARGET_LINK_LIBRARIES(pdg xaudio2 mfplat mfreadwrite mfuuid ole32 propsys)
    ENDIF()
ENDIF()

IF(PDG_OPENAL_LIBRARY)
    TARGET_LINK_LIBRARIES(pdg-lib PUBLIC PkgConfig::PDG_FFMPEG)
    TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC PkgConfig::PDG_FFMPEG)
    IF(TARGET pdg)
        TARGET_LINK_LIBRARIES(pdg PkgConfig::PDG_FFMPEG)
    ENDIF()
    TARGET_LINK_LIBRARIES(pdg-lib PUBLIC ${PDG_OPENAL_LIBRARY})
    TARGET_LINK_LIBRARIES(pdg-lib-debug PUBLIC ${PDG_OPENAL_LIBRARY})
    IF(TARGET pdg)
        TARGET_LINK_LIBRARIES(pdg ${PDG_OPENAL_LIBRARY})
    ENDIF()
ENDIF()

IF(BUILD_TESTING AND (PDG_OPENAL_LIBRARY OR WIN32))
    ADD_EXECUTABLE(pdg-sound-codec-tests ${PDG_SOURCE_DIR}/test/cxx/test-sound-codecs.cpp
        sys/sound-decoders.cpp sys/sound-decoders-ffmpeg.cpp sys/sound-decoders-windows.cpp sys/sound-pcm-stream.cpp sys/sound-pitch.cpp)
    TARGET_INCLUDE_DIRECTORIES(pdg-sound-codec-tests PRIVATE ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps)
    IF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-sound-codec-tests PRIVATE mfplat mfreadwrite mfuuid ole32 propsys)
    ELSE()
        TARGET_LINK_LIBRARIES(pdg-sound-codec-tests PRIVATE PkgConfig::PDG_FFMPEG)
    ENDIF()
    PDG_ADD_TEST(NAME pdg-sound-codecs COMMAND pdg-sound-codec-tests
        ${PDG_SOURCE_DIR}/test/data/sound-tests/tone-mono.wav)
    SET_TESTS_PROPERTIES(pdg-sound-codecs PROPERTIES TIMEOUT 30)
ENDIF()
IF(BUILD_TESTING AND PDG_OPENAL_LIBRARY)
    ADD_EXECUTABLE(pdg-sound-output-tests ${PDG_SOURCE_DIR}/test/cxx/test-sound-output.cpp sys/sound-output-openal.cpp)
    TARGET_INCLUDE_DIRECTORIES(pdg-sound-output-tests PRIVATE ${PDG_INCLUDE_DIRECTORIES} ${OPENAL_INCLUDE_DIR})
    TARGET_LINK_LIBRARIES(pdg-sound-output-tests PRIVATE ${PDG_OPENAL_LIBRARY})
    PDG_ADD_TEST(NAME pdg-sound-output COMMAND pdg-sound-output-tests)
    SET_TESTS_PROPERTIES(pdg-sound-output PROPERTIES TIMEOUT 30)
ENDIF()

# macOS/iOS sound completion must tolerate removal and replay during idle.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-sound-pcm-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-sound-pcm.cpp sys/sound-wave.cpp sys/sound-pitch.cpp sys/sound-decoders.cpp sys/sound-decoders-ffmpeg.cpp sys/sound-decoders-windows.cpp sys/sound-pcm-stream.cpp)
    TARGET_INCLUDE_DIRECTORIES(pdg-sound-pcm-tests PRIVATE ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps)
    IF(PDG_OPENAL_LIBRARY)
        TARGET_LINK_LIBRARIES(pdg-sound-pcm-tests PRIVATE PkgConfig::PDG_FFMPEG)
    ENDIF()
    IF(APPLE)
        TARGET_LINK_LIBRARIES(pdg-sound-pcm-tests PRIVATE "-framework AudioToolbox" "-framework CoreFoundation")
    ENDIF()
    IF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-sound-pcm-tests PRIVATE mfplat mfreadwrite mfuuid ole32 propsys)
    ENDIF()
    IF(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        TARGET_COMPILE_OPTIONS(pdg-sound-pcm-tests PRIVATE -O2)
    ENDIF()
    PDG_ADD_TEST(NAME pdg-sound-pcm COMMAND pdg-sound-pcm-tests)
    SET_TESTS_PROPERTIES(pdg-sound-pcm PROPERTIES TIMEOUT 30)
ENDIF()
IF(BUILD_TESTING AND MACOSX)
    ADD_EXECUTABLE(pdg-sound-lifecycle-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-sound-lifecycle.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-sound-lifecycle-tests PRIVATE
        PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
    TARGET_INCLUDE_DIRECTORIES(pdg-sound-lifecycle-tests PRIVATE ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    TARGET_LINK_DIRECTORIES(pdg-sound-lifecycle-tests PRIVATE
        ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
    TARGET_LINK_LIBRARIES(pdg-sound-lifecycle-tests PRIVATE pdg-lib-debug
        "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
        "-framework CoreFoundation" "-framework Security" "-framework IOKit")
    IF(NOT PDG_HEADLESS)
        TARGET_LINK_LIBRARIES(pdg-sound-lifecycle-tests PRIVATE
            "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
    ENDIF()
    PDG_ADD_TEST(NAME pdg-sound-lifecycle COMMAND pdg-sound-lifecycle-tests)
    SET_TESTS_PROPERTIES(pdg-sound-lifecycle PROPERTIES TIMEOUT 30)
ENDIF()

# Non-rendering benchmark; links the optimized engine, including in Debug builds.
IF(BUILD_TESTING)
    SET(PDG_PHYSICS_BENCHMARKS collider)
    IF(USE_SPRITER AND USE_CHIPMUNK)
        LIST(APPEND PDG_PHYSICS_BENCHMARKS rig)
    ENDIF()
    FOREACH(benchmark ${PDG_PHYSICS_BENCHMARKS})
        ADD_EXECUTABLE(pdg-${benchmark}-perf
            ${PDG_SOURCE_DIR}/test/perf_tests/cpp-${benchmark}/${benchmark}.cpp)
        TARGET_COMPILE_DEFINITIONS(pdg-${benchmark}-perf PRIVATE
            PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP NDEBUG)
        TARGET_INCLUDE_DIRECTORIES(pdg-${benchmark}-perf PRIVATE
            ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps
            ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus ${PDG_SOURCE_DIR}/deps/chipmunk/include)
        TARGET_LINK_DIRECTORIES(pdg-${benchmark}-perf PRIVATE
            ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
        TARGET_LINK_LIBRARIES(pdg-${benchmark}-perf PRIVATE pdg-lib)
        IF(MACOSX)
            TARGET_LINK_LIBRARIES(pdg-${benchmark}-perf PRIVATE
                "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
                "-framework CoreFoundation" "-framework Security" "-framework IOKit")
            IF(NOT PDG_HEADLESS)
                TARGET_LINK_LIBRARIES(pdg-${benchmark}-perf PRIVATE
                    "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
            ENDIF()
        ELSEIF(WIN32)
            TARGET_LINK_LIBRARIES(pdg-${benchmark}-perf PRIVATE
                imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv
                ${OPENGL_LIBRARIES})
        ELSE()
            TARGET_LINK_LIBRARIES(pdg-${benchmark}-perf PRIVATE ${OPENGL_LIBRARIES} dl pthread)
        ENDIF()

        IF(MSVC)
            TARGET_COMPILE_OPTIONS(pdg-${benchmark}-perf PRIVATE "$<$<NOT:$<CONFIG:Debug>>:/O2>")
        ELSE()
            TARGET_COMPILE_OPTIONS(pdg-${benchmark}-perf PRIVATE -O3 -g0)
        ENDIF()
    ENDFOREACH()
ENDIF()

# The coalescing wakeup event is independent of rendering and scripting.
IF(BUILD_TESTING)
    FIND_PACKAGE(Threads REQUIRED)
    ADD_EXECUTABLE(pdg-semaphore-tests ${PDG_SOURCE_DIR}/test/cxx/test-semaphore.cpp)
    TARGET_INCLUDE_DIRECTORIES(pdg-semaphore-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    TARGET_LINK_LIBRARIES(pdg-semaphore-tests PRIVATE Threads::Threads)
    PDG_ADD_TEST(NAME pdg-semaphore COMMAND pdg-semaphore-tests)
    SET_TESTS_PROPERTIES(pdg-semaphore PROPERTIES TIMEOUT 30)
ENDIF()

# Pure pose math has no dependency on GUI, physics, scripting or Spriter.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-animation-pose-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-animation-pose.cpp sys/animationpose.cpp sys/animationcontroller.cpp sys/animationtargets.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-animation-pose-tests PRIVATE PDG_INTERNAL_LIB=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-animation-pose-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    PDG_ADD_TEST(NAME pdg-animation-pose COMMAND pdg-animation-pose-tests)
ENDIF()

# Programmed transforms must work without rendering, Spriter or a physics engine.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-animated-contract-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-animated-contract.cpp sys/animated.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-animated-contract-tests PRIVATE PDG_INTERNAL_LIB=1 PDG_NO_SOUND=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-animated-contract-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    PDG_ADD_TEST(NAME pdg-animated-contract COMMAND pdg-animated-contract-tests)
    ADD_EXECUTABLE(pdg-animation-script-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-animation-scripts.cpp sys/animated.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-animation-script-tests PRIVATE PDG_INTERNAL_LIB=1 PDG_NO_SOUND=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-animation-script-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    PDG_ADD_TEST(NAME pdg-animation-scripts COMMAND pdg-animation-script-tests)
ENDIF()

# The basic physical integrator must work without Spriter, Chipmunk or rendering.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-physicsbody-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-physicsbody.cpp sys/physicsbody.cpp)
    TARGET_INCLUDE_DIRECTORIES(pdg-physicsbody-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    TARGET_SOURCES(pdg-physicsbody-tests PRIVATE sys/jointattributes.cpp)
    PDG_ADD_TEST(NAME pdg-physicsbody COMMAND pdg-physicsbody-tests)
    ADD_EXECUTABLE(pdg-joint-attributes-tests ${PDG_SOURCE_DIR}/test/cxx/test-joint-attributes.cpp sys/jointattributes.cpp)
    TARGET_INCLUDE_DIRECTORIES(pdg-joint-attributes-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    PDG_ADD_TEST(NAME pdg-joint-attributes COMMAND pdg-joint-attributes-tests)
    ADD_EXECUTABLE(pdg-mechanical-joints-tests ${PDG_SOURCE_DIR}/test/cxx/test-mechanical-joints.cpp sys/physicsbody.cpp sys/jointattributes.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-mechanical-joints-tests PRIVATE PDG_INTERNAL_LIB=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-mechanical-joints-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    SET_PROPERTY(TARGET pdg-mechanical-joints-tests PROPERTY PDG_DISABLE_CHIPMUNK_PHYSICS ON)
    PDG_ADD_TEST(NAME pdg-mechanical-joints COMMAND pdg-mechanical-joints-tests)
    IF(USE_CHIPMUNK)
        ADD_EXECUTABLE(pdg-mechanical-joints-chipmunk-tests ${PDG_SOURCE_DIR}/test/cxx/test-mechanical-joints.cpp sys/physicsbody.cpp sys/jointattributes.cpp)
        TARGET_INCLUDE_DIRECTORIES(pdg-mechanical-joints-chipmunk-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/deps/chipmunk/include)
        TARGET_COMPILE_DEFINITIONS(pdg-mechanical-joints-chipmunk-tests PRIVATE PDG_USE_CHIPMUNK_PHYSICS=1 PDG_INTERNAL_LIB=1)
        IF(WIN32)
            TARGET_LINK_LIBRARIES(pdg-mechanical-joints-chipmunk-tests PRIVATE ${CHIPMUNK_LINK_DIRS}/Release/chipmunk.lib)
        ELSE()
            TARGET_LINK_LIBRARIES(pdg-mechanical-joints-chipmunk-tests PRIVATE ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/chipmunk/src/libchipmunk.a)
        ENDIF()
        PDG_ADD_TEST(NAME pdg-mechanical-joints-chipmunk COMMAND pdg-mechanical-joints-chipmunk-tests)
        # Standalone optimized comparison; intentionally not a timing pass/fail test.
        ADD_EXECUTABLE(pdg-joint-solver-perf
            ${PDG_SOURCE_DIR}/test/perf_tests/cpp-joint-solver/joint-solver.cpp
            sys/physicsbody.cpp sys/jointattributes.cpp)
        TARGET_INCLUDE_DIRECTORIES(pdg-joint-solver-perf PRIVATE
            ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/deps/chipmunk/include)
        TARGET_COMPILE_DEFINITIONS(pdg-joint-solver-perf PRIVATE
            PDG_USE_CHIPMUNK_PHYSICS=1 PDG_INTERNAL_LIB=1 NDEBUG)
        GET_TARGET_PROPERTY(PDG_JOINT_PERF_LIBRARIES pdg-mechanical-joints-chipmunk-tests LINK_LIBRARIES)
        TARGET_LINK_LIBRARIES(pdg-joint-solver-perf PRIVATE ${PDG_JOINT_PERF_LIBRARIES})
        IF(MSVC)
            TARGET_COMPILE_OPTIONS(pdg-joint-solver-perf PRIVATE "$<$<NOT:$<CONFIG:Debug>>:/O2>")
        ELSE()
            TARGET_COMPILE_OPTIONS(pdg-joint-solver-perf PRIVATE -O3)
        ENDIF()
    ENDIF()
    # Exercise both null-object diagnostic policies in every build configuration.
    FOREACH(mode debug release)
        SET(target pdg-nophysics-${mode}-tests)
        ADD_EXECUTABLE(${target}
            ${PDG_SOURCE_DIR}/test/cxx/test-nophysics-diagnostics.cpp sys/physicsbody.cpp)
        TARGET_INCLUDE_DIRECTORIES(${target} PRIVATE ${PDG_SOURCE_DIR}/src/inc)
        IF(mode STREQUAL "debug")
            IF(MSVC)
                TARGET_COMPILE_DEFINITIONS(${target} PRIVATE PDG_TEST_FORCE_DEBUG_DIAGNOSTICS)
            ELSE()
                TARGET_COMPILE_OPTIONS(${target} PRIVATE -UNDEBUG)
            ENDIF()
            SET(expect_debug ON)
        ELSE()
            TARGET_COMPILE_DEFINITIONS(${target} PRIVATE NDEBUG)
            SET(expect_debug OFF)
        ENDIF()
        PDG_ADD_TEST(NAME pdg-nophysics-${mode} TARGET ${target} COMMAND ${CMAKE_COMMAND}
            -DTEST_PROGRAM=$<TARGET_FILE:${target}> -DEXPECT_DEBUG=${expect_debug}
            -P ${PDG_SOURCE_DIR}/test/cxx/check-nophysics-diagnostics.cmake)
    ENDFOREACH()
    # These standalone contracts deliberately do not link Chipmunk.
    FOREACH(target pdg-physicsbody-tests pdg-nophysics-debug-tests pdg-nophysics-release-tests)
        IF(NOT target STREQUAL "pdg-physicsbody-tests")
            TARGET_SOURCES(${target} PRIVATE sys/jointattributes.cpp)
        ENDIF()
        SET_PROPERTY(TARGET ${target} PROPERTY PDG_DISABLE_CHIPMUNK_PHYSICS ON)
    ENDFOREACH()
ENDIF()

IF(BUILD_TESTING)
    # Exercise the portable decoder even on macOS, whose engine uses ImageIO.
    CONFIGURE_FILE(${PDG_SOURCE_DIR}/deps/png/scripts/pnglibconf.h.prebuilt
        ${CMAKE_CURRENT_BINARY_DIR}/png-config/pnglibconf.h COPYONLY)
    ADD_EXECUTABLE(pdg-png-decoder-tests
        ${PDG_SOURCE_DIR}/test/cxx/png_decoder_test.cpp sys/image-png.cpp ${PNG_SOURCES})
    TARGET_COMPILE_DEFINITIONS(pdg-png-decoder-tests PRIVATE
        PDG_INTERNAL_LIB=1 PDG_NO_GUI=1 PNG_ARM_NEON_OPT=0)
    TARGET_INCLUDE_DIRECTORIES(pdg-png-decoder-tests PRIVATE
        ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps
        ${CMAKE_CURRENT_BINARY_DIR}/png-config)
    IF(MSVC)
        TARGET_INCLUDE_DIRECTORIES(pdg-png-decoder-tests PRIVATE
            ${PDG_SOURCE_DIR}/deps/node/deps/zlib)
        TARGET_LINK_LIBRARIES(pdg-png-decoder-tests PRIVATE
            ${PDG_NODE_RELEASE_DIR}/lib/zlib.lib
            ${PDG_NODE_RELEASE_DIR}/lib/zlib_adler32_simd.lib
            ${PDG_NODE_RELEASE_DIR}/lib/zlib_data_chunk_simd.lib)
        SET_PROPERTY(TARGET pdg-png-decoder-tests PROPERTY
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    ELSEIF(NOT MACOSX AND PDG_NODE_STATIC_ZLIB_LIBS)
        # Node splits zlib across archives, including ARM64 SIMD implementations.
        TARGET_LINK_LIBRARIES(pdg-png-decoder-tests PRIVATE ${PDG_NODE_STATIC_ZLIB_LIBS})
    ELSE()
        FIND_PACKAGE(ZLIB REQUIRED)
        TARGET_LINK_LIBRARIES(pdg-png-decoder-tests PRIVATE ZLIB::ZLIB)
    ENDIF()
    SET_PROPERTY(TARGET pdg-png-decoder-tests PROPERTY PDG_DISABLE_LIBJPEG ON)
    PDG_ADD_TEST(NAME pdg-png-decoder COMMAND pdg-png-decoder-tests)
ENDIF()

IF(BUILD_TESTING AND NOT PDG_HEADLESS)
    ADD_EXECUTABLE(pdg-polygon-tessellation-tests
        ${PDG_SOURCE_DIR}/test/cxx/polygon_tessellation_test.cpp
        sys/polygon.cpp sys/spline.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-polygon-tessellation-tests PRIVATE PDG_INTERNAL_LIB=1 PDG_POLYGON_TESTING=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-polygon-tessellation-tests PRIVATE
        ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/deps
        ${PDG_SOURCE_DIR}/deps/libtess2/Include)
    TARGET_LINK_LIBRARIES(pdg-polygon-tessellation-tests PRIVATE libtess2_static)
    IF(MSVC)
        SET_PROPERTY(TARGET pdg-polygon-tessellation-tests PROPERTY
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    ENDIF()
    PDG_ADD_TEST(NAME pdg-polygon-tessellation COMMAND pdg-polygon-tessellation-tests)

    ADD_EXECUTABLE(pdg-view-animation-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-view-animation.cpp
        ${PDG_SOURCE_DIR}/test/cxx/test-text-cache.cpp app/View.cpp app/ScrollingView.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-view-animation-tests PRIVATE
        PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
    TARGET_INCLUDE_DIRECTORIES(pdg-view-animation-tests PRIVATE
        ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps
        ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    TARGET_LINK_DIRECTORIES(pdg-view-animation-tests PRIVATE
        ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
    TARGET_LINK_LIBRARIES(pdg-view-animation-tests PRIVATE pdg-lib-debug)
    IF(MACOSX)
        TARGET_LINK_LIBRARIES(pdg-view-animation-tests PRIVATE
            "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
            "-framework CoreFoundation" "-framework Security" "-framework IOKit")
        IF(NOT PDG_HEADLESS)
            TARGET_LINK_LIBRARIES(pdg-view-animation-tests PRIVATE
                "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ENDIF()
    ELSEIF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-view-animation-tests PRIVATE
            imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv
            ${OPENGL_LIBRARIES})
    ELSE()
        TARGET_LINK_LIBRARIES(pdg-view-animation-tests PRIVATE ${OPENGL_LIBRARIES} dl pthread)
    ENDIF()
    PDG_ADD_TEST(NAME pdg-view-animation COMMAND pdg-view-animation-tests)
    IF(WIN32 OR (MACOSX AND USE_GLFW_MAC) OR (UNIX AND NOT APPLE AND NOT EMSCRIPTEN))
        ADD_EXECUTABLE(pdg-application-focus-tests ${PDG_SOURCE_DIR}/test/cxx/test-application-focus.cpp)
        TARGET_COMPILE_DEFINITIONS(pdg-application-focus-tests PRIVATE
            PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
        TARGET_INCLUDE_DIRECTORIES(pdg-application-focus-tests PRIVATE
            ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps
            ${PDG_SOURCE_DIR}/deps/glfw/include)
        TARGET_LINK_DIRECTORIES(pdg-application-focus-tests PRIVATE
            ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
        TARGET_LINK_LIBRARIES(pdg-application-focus-tests PRIVATE pdg-lib-debug)
        IF(MACOSX)
            TARGET_LINK_LIBRARIES(pdg-application-focus-tests PRIVATE
                "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
                "-framework CoreFoundation" "-framework Security" "-framework IOKit"
                "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ELSEIF(WIN32)
            TARGET_COMPILE_DEFINITIONS(pdg-application-focus-tests PRIVATE NOMINMAX)
            TARGET_LINK_LIBRARIES(pdg-application-focus-tests PRIVATE
                imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv ${OPENGL_LIBRARIES})
        ELSE()
            TARGET_LINK_LIBRARIES(pdg-application-focus-tests PRIVATE ${OPENGL_LIBRARIES} dl pthread)
        ENDIF()
        PDG_ADD_TEST(NAME pdg-application-focus COMMAND pdg-application-focus-tests)
        SET_TESTS_PROPERTIES(pdg-application-focus PROPERTIES TIMEOUT 15 SKIP_RETURN_CODE 77)
    ENDIF()
    IF(WIN32 OR (MACOSX AND USE_GLFW_MAC) OR (UNIX AND NOT APPLE AND NOT EMSCRIPTEN))
        ADD_EXECUTABLE(pdg-quit-request-tests ${PDG_SOURCE_DIR}/test/cxx/test-quit-request.cpp)
        TARGET_COMPILE_DEFINITIONS(pdg-quit-request-tests PRIVATE
            PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
        TARGET_INCLUDE_DIRECTORIES(pdg-quit-request-tests PRIVATE
            ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps
            ${PDG_SOURCE_DIR}/deps/glfw/include ${PDG_SOURCE_DIR}/deps/chipmunk/include)
        TARGET_LINK_DIRECTORIES(pdg-quit-request-tests PRIVATE
            ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
        TARGET_LINK_LIBRARIES(pdg-quit-request-tests PRIVATE pdg-lib-debug)
        IF(MACOSX)
            TARGET_LINK_LIBRARIES(pdg-quit-request-tests PRIVATE
                "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
                "-framework CoreFoundation" "-framework Security" "-framework IOKit"
                "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ELSEIF(WIN32)
            TARGET_COMPILE_DEFINITIONS(pdg-quit-request-tests PRIVATE NOMINMAX)
            TARGET_LINK_LIBRARIES(pdg-quit-request-tests PRIVATE
                imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv ${OPENGL_LIBRARIES})
        ELSE()
            FIND_PACKAGE(X11 REQUIRED)
            TARGET_LINK_LIBRARIES(pdg-quit-request-tests PRIVATE ${OPENGL_LIBRARIES} dl pthread X11::X11)
        ENDIF()
        PDG_ADD_TEST(NAME pdg-quit-request COMMAND pdg-quit-request-tests)
        PDG_ADD_TEST(NAME pdg-quit-request-explicit COMMAND pdg-quit-request-tests explicit)
        PDG_ADD_TEST(NAME pdg-quit-request-handler COMMAND pdg-quit-request-tests inside-handler)
        PDG_ADD_TEST(NAME pdg-quit-window COMMAND pdg-quit-request-tests window)
        SET_TESTS_PROPERTIES(pdg-quit-window PROPERTIES TIMEOUT 15 SKIP_RETURN_CODE 77)
        SET_TESTS_PROPERTIES(pdg-quit-request pdg-quit-request-explicit pdg-quit-request-handler PROPERTIES TIMEOUT 15)
    ENDIF()
    IF(MACOSX AND USE_GLFW_MAC)
        ADD_EXECUTABLE(pdg-retina-placement-tests ${PDG_SOURCE_DIR}/test/cxx/test-retina-placement.mm)
        TARGET_COMPILE_DEFINITIONS(pdg-retina-placement-tests PRIVATE
            PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
        TARGET_INCLUDE_DIRECTORIES(pdg-retina-placement-tests PRIVATE
            ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps
            ${PDG_SOURCE_DIR}/deps/glfw/include)
        TARGET_LINK_DIRECTORIES(pdg-retina-placement-tests PRIVATE
            ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
        TARGET_LINK_LIBRARIES(pdg-retina-placement-tests PRIVATE pdg-lib-debug
            "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
            "-framework CoreFoundation" "-framework Security" "-framework IOKit"
            "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        PDG_ADD_TEST(NAME pdg-retina-placement COMMAND pdg-retina-placement-tests)
        SET_TESTS_PROPERTIES(pdg-retina-placement PROPERTIES TIMEOUT 30)
        PDG_ADD_TEST(NAME pdg-retina-placement-software COMMAND pdg-retina-placement-tests --software-renderer)
        SET_TESTS_PROPERTIES(pdg-retina-placement-software PROPERTIES TIMEOUT 60)
    ENDIF()
ENDIF()

# Attribute animation is independent of a graphics context or physics solver.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-animated-attributes-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-animated-attributes.cpp
        sys/animated.cpp sys/attributes.cpp sys/animatedattributes.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-animated-attributes-tests PRIVATE PDG_INTERNAL_LIB=1 PDG_NO_GUI=1 PDG_NO_SOUND=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-animated-attributes-tests PRIVATE
        ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/deps)
    PDG_ADD_TEST(NAME pdg-animated-attributes COMMAND pdg-animated-attributes-tests)
ENDIF()

IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-camera-tests ${PDG_SOURCE_DIR}/test/cxx/test-camera.cpp sys/camera.cpp sys/inputmanager.cpp sys/animated.cpp sys/eventemitter.cpp sys/eventmanager.cpp sys/userdata.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-camera-tests PRIVATE PDG_INTERNAL_LIB=1 PDG_NO_GUI=1 PDG_NO_SOUND=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-camera-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    PDG_ADD_TEST(NAME pdg-camera COMMAND pdg-camera-tests)
ENDIF()

# Scene behavior is verified natively, including headless-compatible updates.
IF(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-scene-tests
        ${PDG_SOURCE_DIR}/test/cxx/test-scene.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-scene-tests PRIVATE
        PDG_INTERNAL_LIB=1 PDG_PROJECT=PDG_PROJECT_C_ONLY_APP)
    TARGET_INCLUDE_DIRECTORIES(pdg-scene-tests PRIVATE
        ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps
        ${PDG_SOURCE_DIR}/deps/SpriterPlusPlus ${PDG_SOURCE_DIR}/deps/chipmunk/include)
    TARGET_LINK_DIRECTORIES(pdg-scene-tests PRIVATE
        ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
    TARGET_LINK_LIBRARIES(pdg-scene-tests PRIVATE pdg-lib-debug)
    IF(MACOSX)
        TARGET_LINK_LIBRARIES(pdg-scene-tests PRIVATE
            "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
            "-framework CoreFoundation" "-framework Security" "-framework IOKit")
        IF(NOT PDG_HEADLESS)
            TARGET_LINK_LIBRARIES(pdg-scene-tests PRIVATE
                "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ENDIF()
    ELSEIF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-scene-tests PRIVATE
            imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv
            ${OPENGL_LIBRARIES})
    ELSE()
        TARGET_LINK_LIBRARIES(pdg-scene-tests PRIVATE ${OPENGL_LIBRARIES} dl pthread)
    ENDIF()
    PDG_ADD_TEST(NAME pdg-scene COMMAND pdg-scene-tests)
ENDIF()

OPTION(PDG_BUILD_DRAWING_CONVERTER "Build the local polygon-to-Drawing stream encoder" OFF)
IF(PDG_BUILD_DRAWING_CONVERTER)
    ADD_EXECUTABLE(pdg-encode-drawing ${PDG_SOURCE_DIR}/tools/pose-converter/encode-drawing.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-encode-drawing PRIVATE PDG_INTERNAL_LIB=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-encode-drawing PRIVATE ${PDG_INCLUDE_DIRECTORIES} ${PDG_SOURCE_DIR}/deps)
    TARGET_LINK_DIRECTORIES(pdg-encode-drawing PRIVATE ${PDG_SOURCE_DIR}/build/${BUILD_SUBDIR}/glfw/src)
    TARGET_LINK_LIBRARIES(pdg-encode-drawing PRIVATE pdg-lib)
    IF(MACOSX)
        TARGET_LINK_LIBRARIES(pdg-encode-drawing PRIVATE
            "-framework AppKit" "-framework CoreGraphics" "-framework AudioToolbox"
            "-framework CoreFoundation" "-framework Security" "-framework IOKit")
        IF(NOT PDG_HEADLESS)
            TARGET_LINK_LIBRARIES(pdg-encode-drawing PRIVATE "-framework OpenGL" "-framework GLUT" ${OPENGL_LIBRARIES})
        ENDIF()
    ELSEIF(WIN32)
        TARGET_LINK_LIBRARIES(pdg-encode-drawing PRIVATE
            imm32 psapi winmm user32 strmiids bcrypt advapi32 crypt32 userenv ${OPENGL_LIBRARIES})
    ELSE()
        TARGET_LINK_LIBRARIES(pdg-encode-drawing PRIVATE ${OPENGL_LIBRARIES} dl pthread)
    ENDIF()
ENDIF()

OPTION(PDG_BUILD_NATIVE_NETWORK "Build the optional C++ network API and its unit tests" OFF)
IF(PDG_BUILD_NATIVE_NETWORK)
    IF(EMSCRIPTEN)
        MESSAGE(FATAL_ERROR "PDG_BUILD_NATIVE_NETWORK cannot be used in Web builds")
    ENDIF()
    INCLUDE("${CMAKE_CURRENT_SOURCE_DIR}/sys/net/integration.cmake")
ENDIF()

# Linux uses the system libjpeg headers and ABI for its UI textures.
IF(BUILD_TESTING AND NOT MACOSX AND NOT WIN32)
    ADD_EXECUTABLE(pdg-jpeg-decoder-tests
        ${PDG_SOURCE_DIR}/test/cxx/jpeg_decoder_test.cpp sys/image-jpeg.cpp)
    TARGET_COMPILE_DEFINITIONS(pdg-jpeg-decoder-tests PRIVATE PDG_INTERNAL_LIB=1 PDG_NO_GUI=1)
    TARGET_INCLUDE_DIRECTORIES(pdg-jpeg-decoder-tests PRIVATE
        ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps)
    TARGET_LINK_LIBRARIES(pdg-jpeg-decoder-tests PRIVATE JPEG::JPEG)
    PDG_ADD_TEST(NAME pdg-jpeg-decoder COMMAND pdg-jpeg-decoder-tests
        ${PDG_SOURCE_DIR}/test/data/earthmap.jpg
        ${PDG_SOURCE_DIR}/test/data/jupitermap2.jpg
        ${PDG_SOURCE_DIR}/test/data/moonmap2.jpg)
    IF(NOT PDG_HEADLESS)
        ADD_EXECUTABLE(pdg-unix-font-tests
            ${PDG_SOURCE_DIR}/test/cxx/unix_font_test.cpp sys/font-impl.cpp)
        TARGET_COMPILE_DEFINITIONS(pdg-unix-font-tests PRIVATE PDG_INTERNAL_LIB=1)
        TARGET_INCLUDE_DIRECTORIES(pdg-unix-font-tests PRIVATE
            ${PDG_SOURCE_DIR}/src/inc ${PDG_SOURCE_DIR}/src/sys ${PDG_SOURCE_DIR}/deps)
        TARGET_COMPILE_OPTIONS(pdg-unix-font-tests PRIVATE -ffunction-sections -fdata-sections)
        TARGET_LINK_OPTIONS(pdg-unix-font-tests PRIVATE -Wl,--gc-sections)
        TARGET_LINK_LIBRARIES(pdg-unix-font-tests PRIVATE Freetype::Freetype Fontconfig::Fontconfig)
        PDG_ADD_TEST(NAME pdg-unix-font COMMAND pdg-unix-font-tests)
        SET_TESTS_PROPERTIES(pdg-unix-font PROPERTIES SKIP_RETURN_CODE 77)
    ENDIF()
ENDIF()

if(BUILD_TESTING)
    ADD_EXECUTABLE(pdg-input-tests ${PDG_SOURCE_DIR}/test/cxx/test-input.cpp sys/inputmanager.cpp)
    TARGET_INCLUDE_DIRECTORIES(pdg-input-tests PRIVATE ${PDG_SOURCE_DIR}/src/inc)
    PDG_ADD_TEST(NAME pdg-input COMMAND pdg-input-tests)
endif()
