CC=emcc
APPNAME=math
OUT_DIR=$(HOME)/MATHEMATIC/public/wasm
OUT=$(OUT_DIR)/$(APPNAME).js

DIR=$(HOME)/MATHEMATIC/math/cpp

# Flags: raggruppate per chiarezza
# Nota: --bind è fondamentale per EMSCRIPTEN_BINDINGS
EM_FLAGS=--bind \
         -s USE_ZLIB=1 \
         -s EXPORTED_RUNTIME_METHODS=ccall,cwrap \
         -s NO_DISABLE_EXCEPTION_CATCHING \
         -s ALLOW_MEMORY_GROWTH=1

CFLAGS=-fPIC -Wall -g -std=c++11 -Dv_eng $(EM_FLAGS)

LIB=-lembind

INCLUDE=-I./ \
        -I$(DIR)/CMat/Hash \
        -I$(DIR)/CMat/cgi \
        -I$(DIR)/CMat \
        -I$(DIR)/CMat/interprete/include \
        -I$(DIR)/CMat/system/include \
        -I$(DIR)/CMat/Curva/include \
        -I$(DIR)/Utils \
        -I$(DIR)/libXML/include

SRCFILES=$(DIR)/CMat/Hash/Hash.cpp \
        $(DIR)/CMat/system/source/system.cpp \
        $(DIR)/CMat/interprete/source/Interprete.cpp \
        $(DIR)/CMat/interprete/source/Espressione.cpp \
        $(DIR)/CMat/interprete/source/ITRNode.cpp \
        $(DIR)/CMat/interprete/source/ext_funz.cpp \
        $(DIR)/CMat/funzione.cpp \
        $(DIR)/CMat/variabile.cpp \
        $(DIR)/CMat/matrix.cpp \
        $(DIR)/Utils/Utils.cpp \
        $(DIR)/CMat/Curva/source/Curva.cpp \
        $(DIR)/CMat/Curva/source/matrice.cpp \
        $(DIR)/CMat/cgi/cgi_base.cpp \
        $(DIR)/Utils/field.cpp \
        $(DIR)/libXML/source/xml.cpp \
        $(DIR)/libXML/source/parser.cpp \
        math.cpp

# Target principale
all: $(APPNAME)

$(APPNAME): $(SRCFILES)
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) $(INCLUDE) $(SRCFILES) -o $(OUT) $(LIB)

clean:
	rm -f $(OUT) $(OUT_DIR)/$(APPNAME).wasm
