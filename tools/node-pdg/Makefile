# -------------------------------------------
# Makefile
#
# Written by Ed Zavada, 2012
# Copyright (c) 2012, Dream Rock Studios, LLC
#
# Permission is hereby granted, free of charge, to any person obtaining a
# copy of this software and associated documentation files (the
# "Software"), to deal in the Software without restriction, including
# without limitation the rights to use, copy, modify, merge, publish,
# distribute, sublicense, and/or sell copies of the Software, and to permit
# persons to whom the Software is furnished to do so, subject to the
# following conditions:
#
# The above copyright notice and this permission notice shall be included
# in all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
# OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
# MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
# NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
# DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
# OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
# USE OR OTHER DEALINGS IN THE SOFTWARE.
#
# -------------------------------------------

TESTS = test/*.js
PLATFORM = $(shell uname)
PDG_NODE ?= $(PDG_ROOT)/tools/node

all: build

build: clean configure compile

configure:
	node-gyp configure

compile: configure
	node-gyp build

compile-verbose: 
	node-gyp -verbose build

check-dylib:
    # Compare actual Node exports (and ELF dependency exports) so expected imports
    # stay quiet and unexpected dynamic lookups remain visible.
    ifeq ($(PLATFORM),Darwin)
	    -@{ nm -gUj "$(PDG_NODE)" | awk '{ print "NODE_EXPORT", $$0 }'; \
		    nm -mu "$(PDG_ROOT)/node_modules/pdg/build/Release/pdg.node"; \
		    } | awk '$$1 == "NODE_EXPORT" { exports[$$2] = 1; next } \
		        /\(dynamically looked up\)/ && !($$3 in exports)'
    else
	    -@{ { nm -D --defined-only "$(PDG_NODE)"; \
		        ldd "$(PDG_ROOT)/node_modules/pdg/build/Release/pdg.node" \
		            | awk '$$2 == "=>" && $$3 ~ /^\// { sub(/^[^=]*=>[[:space:]]*/, ""); sub(/[[:space:]]+\(0x[[:xdigit:]]+\)$$/, ""); print }' \
		            | while IFS= read -r library; do nm -D --defined-only "$$library"; done; \
		        } | awk '{ symbol = $$NF; sub(/@.*/, "", symbol); print "NODE_EXPORT", symbol }'; \
		    nm -u "$(PDG_ROOT)/node_modules/pdg/build/Release/pdg.node"; \
		    } | awk '$$1 == "NODE_EXPORT" { exports[$$2] = 1; next } \
		        $$1 == "U" && $$2 !~ /@/ && !($$2 in exports)'
    endif

test: 
	echo "TODO: add tests to node package"

clean:
	rm -f pdg.node
	rm -Rf build
	rm -f .lock-wscript
	rm -f src/.lock-wscript


.PHONY: all clean test build configure compile compile-verbose check-dylib

