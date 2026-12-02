# Shared embedded JavaScript inputs for CMake and the iOS Xcode targets.
	SET( JS_FILES
		"${PDG_SOURCE_DIR}/src/js/net_bytes.js"
		"${PDG_SOURCE_DIR}/src/js/net_transport.js"
		"${PDG_SOURCE_DIR}/src/js/net_websocket_client.js"
		"${PDG_SOURCE_DIR}/src/js/net_websocket_server.js"
		"${PDG_SOURCE_DIR}/src/js/net_transport_selector.js"
		"${PDG_SOURCE_DIR}/src/js/net_webtransport_client.js"
		"${PDG_SOURCE_DIR}/src/js/net_webtransport_native.js"
		"${PDG_SOURCE_DIR}/src/js/net_webtransport_server.js"
		"${PDG_SOURCE_DIR}/src/js/net_ws_bundle.js"
		"${PDG_SOURCE_DIR}/src/js/interface_metadata.js"
		"${PDG_SOURCE_DIR}/src/js/interface_metadata_data.js"
		"${PDG_SOURCE_DIR}/src/js/twist_drawing.js"
		"${PDG_SOURCE_DIR}/src/js/coordinates.js"
		"${PDG_SOURCE_DIR}/src/js/color.js"
		"${PDG_SOURCE_DIR}/src/js/netclient.js"
		"${PDG_SOURCE_DIR}/src/js/netconnection.js"
		"${PDG_SOURCE_DIR}/src/js/netserver.js"
		"${PDG_SOURCE_DIR}/src/js/dump.js"
	)

    # iOS is a client-only TCP/UDP runtime; omit Node server/WebSocket modules.
    SET(JS_JSC_SHARED_FILES ${JS_FILES})
    LIST(FILTER JS_JSC_SHARED_FILES EXCLUDE REGEX "/(netserver|net_websocket_client|net_websocket_server|net_webtransport_server|net_ws_bundle)\\.js$")
	SET( JS_JSC_IOS_FILES
        "${PDG_SOURCE_DIR}/src/bindings/jsc-ios/net_ios_transport.js"
		"${PDG_SOURCE_DIR}/src/bindings/javascript/pdg.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/linkedlist.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/assert.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/child_process.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/console.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/events.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/fs.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/module.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/os.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/path.js"
		"${PDG_SOURCE_DIR}/deps/node/lib/punycode.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/timers.js"
		"${PDG_SOURCE_DIR}/deps/node/lib/url.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/util.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/vm.js"
		"${PDG_SOURCE_DIR}/src/bindings/jsc-ios/pdg_main.js"
	)

	SET( JS_NODE_FILES
		"${PDG_SOURCE_DIR}/src/bindings/javascript/pdg.js"
		"${PDG_SOURCE_DIR}/src/bindings/node/pdg_main_v24.js"
		"${PDG_SOURCE_DIR}/src/bindings/node/pdg_bootstrap.js"
	)
