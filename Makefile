# Makefile du projet Géométrie
#
# Cibles disponibles : all (défaut), run, rerun, test, clean, distclean, help
# Exemples :
#   make            # compile l'exécutable
#   make run        # compile puis lance le programme
#   make run  ="data/points.txt"
#   make test       # compile et exécute les tests

# --- Arborescence ------------------------------------------------------------

IDIR := include
SDIR := src
TDIR := tests
ODIR := obj
BDIR := bin
LDIR := lib

# --- Outils (valeurs par défaut modifiables : make CXX=... LDFLAGS=... ...) ---

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -g -I$(IDIR) -U _DEBUG_

# --- Détection de la plateforme ----------------------------------------------
#
# IS_WINDOWS  : la cible est Windows/MinGW (.exe, pas de rpath, copie de DLL).
# SHELL_POSIX : les recettes sont interprétées par un shell POSIX (Linux,
#               shell MSYS2/MinGW) -> mkdir -p, rm -rf, ./programme.
#               Sinon Windows natif (cmd.exe/PowerShell + mingw32-make)
#               -> mkdir, rmdir /s /q, .\programme. Aucune commande du shell
#               (find, boucle for...) n'est utilisée : tout est fait par make
#               lui-même ($(wildcard), cibles .run), donc portable partout.

# Cible Windows/MinGW : environnement Windows (OS=Windows_NT, défini par
# cmd.exe, PowerShell et le shell MSYS2) ou compilateur « mingw »
# (cross-compilation depuis Linux).
IS_WINDOWS := 0
ifeq ($(OS),Windows_NT)
  IS_WINDOWS := 1
endif
ifneq ($(findstring mingw,$(CXX)),)
  IS_WINDOWS := 1
endif

# SHELL_POSIX se base sur $(SHELL) — le shell que make utilise réellement
# pour les recettes — et non sur uname ou une sonde exécutée : la détection
# est ainsi toujours cohérente avec l'exécution, même quand mingw32-make
# est lancé depuis cmd.exe/PowerShell avec MSYS2 dans le PATH (où uname
# répondrait « MINGW... » alors que les recettes tournent sous cmd.exe et
# où « mkdir -p » échoue). Aucune commande shell n'est exécutée ici :
# pas de bruit du type « Le chemin d'accès est introuvable » sous cmd.exe.
SHELL_POSIX := 1
ifeq ($(IS_WINDOWS),1)
  SHELL_POSIX :=
  ifneq ($(findstring bash,$(SHELL)),)
    SHELL_POSIX := 1
  endif
  ifneq ($(findstring zsh,$(SHELL)),)
    SHELL_POSIX := 1
  endif
  ifneq ($(findstring /sh,$(SHELL)),)
    SHELL_POSIX := 1
  endif
  ifneq ($(findstring \sh,$(SHELL)),)
    SHELL_POSIX := 1
  endif
  ifneq ($(filter sh sh.exe,$(SHELL)),)
    SHELL_POSIX := 1
  endif
endif

ifeq ($(IS_WINDOWS),1)
  EXEEXT := .exe
else
  EXEEXT :=
endif

# Dans les recettes, « mkdir » est préfixé par « - » (-@mkdir ...) : sous
# cmd.exe, créer un dossier déjà présent fait échouer la commande, alors
# que les recettes de compilation créent le dossier à chaque fois.
# (Avec « mkdir -p » POSIX, la tolérance ne change rien.)

ifeq ($(SHELL_POSIX),1)
  MKDIR      := mkdir -p
  COPY_FILE  := cp -f
  RUN_PREFIX := ./
else
  MKDIR      := mkdir
  COPY_FILE  := copy /Y
  RUN_PREFIX := .\\
endif

# --- Options d'édition des liens, selon la plateforme ------------------------

ifeq ($(IS_WINDOWS),1)
  # Pas de -rpath sous Windows/PE : la DLL est copiée dans bin/ (voir plus bas).
  # Liaison entièrement statique : les .exe tournent sans le runtime MinGW
  # (libstdc++, libgcc, libwinpthread...) dans le PATH ; seule
  # bmp_image_manager.dll, copiée dans bin/, est requise.
  LDFLAGS ?= -static
  # -Bdynamic uniquement pour bmp_image_manager : avec -static, ld ignorerait
  # sa bibliothèque d'import (.dll.a) ; tout le reste reste lié statiquement.
  LDLIBS  ?= -Wl,-Bdynamic -L$(LDIR) -lbmp_image_manager -Wl,-Bstatic
else
  LDFLAGS ?= -Wl,-rpath,'$$ORIGIN/../lib'
  LDLIBS  ?= -lm -L$(LDIR) -lbmp_image_manager
endif

# --- Bibliothèque bmp_image_manager ------------------------------------------
#
# Sous Windows, la DLL doit se trouver à côté de chaque exécutable : on la
# copie dans bin/ (BMP_DLL_BIN, prérequis « ordre seulement » des exécutables).

ifeq ($(IS_WINDOWS),1)
  BMP_IMPORT_LIB  := $(LDIR)/libbmp_image_manager.dll.a
  BMP_RUNTIME_DLL := $(LDIR)/bmp_image_manager.dll
  BMP_DLL_BIN     := $(BDIR)/bmp_image_manager.dll

  ifeq ($(wildcard $(BMP_IMPORT_LIB)),)
    $(warning $(BMP_IMPORT_LIB) introuvable : compiler la bibliothèque Windows - voir l'en-tête de ce Makefile)
  endif
  ifeq ($(wildcard $(BMP_RUNTIME_DLL)),)
    $(warning $(BMP_RUNTIME_DLL) introuvable : compiler la bibliothèque Windows - voir l'en-tête de ce Makefile)
  endif
else
  BMP_DLL_BIN :=
  ifeq ($(wildcard $(LDIR)/libbmp_image_manager.so),)
    $(warning $(LDIR)/libbmp_image_manager.so introuvable : compiler la bibliothèque Linux - voir l'en-tête de ce Makefile)
  endif
endif

# --- Fichiers ----------------------------------------------------------------
#
# Pas de `find` ( absent de cmd.exe ) : $(wildcard) est une fonction interne
# de GNU make, portable. Les motifs couvrent src/, src/<sous-dossier>/ et
# src/<sous-dossier>/<sous-sous-dossier>/.

TARGET  := $(BDIR)/monaplie$(EXEEXT)

SRCS      := $(sort $(wildcard $(SDIR)/*.cpp $(SDIR)/*/*.cpp $(SDIR)/*/*/*.cpp))
OBJS      := $(patsubst $(SDIR)/%.cpp,$(ODIR)/%.o,$(SRCS))
MAIN_OBJS := $(ODIR)/main.o
LIB_OBJS  := $(filter-out $(MAIN_OBJS),$(OBJS))

TEST_SRCS := $(wildcard $(TDIR)/*.cpp)
TEST_OBJS := $(patsubst $(TDIR)/%.cpp,$(ODIR)/tests/%.o,$(TEST_SRCS))
TEST_BINS := $(patsubst $(TDIR)/%.cpp,$(BDIR)/%$(EXEEXT),$(TEST_SRCS))
TEST_RUNS := $(addsuffix .run,$(TEST_BINS))

DEPS := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

# --- Comportement ------------------------------------------------------------

.DEFAULT_GOAL := all
.DELETE_ON_ERROR:
# Les binaires/objets de test ne sont référencés que par des règles implicites :
# sans ceci, make les considérerait comme intermédiaires et les supprimerait
# après chaque `make test` (recompilation complète à chaque fois).
.PRECIOUS: $(TEST_BINS) $(TEST_OBJS)

.PHONY: all run rerun test clean distclean delete help FORCE

all: $(TARGET)

# --- Édition des liens -------------------------------------------------------

$(TARGET): $(OBJS) | $(BDIR) $(BMP_DLL_BIN)
	@echo "  LD      $@"
	@$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Exécution d'un test : une cible par test (pas de boucle shell, portable
# cmd.exe comme shell POSIX). L'ordre de TEST_RUNS est respecté et make
# s'arrête au premier échec, comme l'ancien `set -e; for ...`.
# FORCE (toujours hors date) relance le test à chaque `make test` ; on ne met
# pas les .run dans .PHONY car cela empêcherait la recherche de cette règle
# implicite par GNU make.

$(BDIR)/%.run: $(BDIR)/% FORCE
	@echo "  TEST    $<"
	@$(RUN_PREFIX)$<

FORCE:

$(BDIR)/%$(EXEEXT): $(ODIR)/tests/%.o $(LIB_OBJS) | $(BDIR) $(BMP_DLL_BIN)
	@echo "  LD      $@"
	@$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Sous Windows uniquement : copie de la DLL runtime à côté des exécutables.
ifeq ($(IS_WINDOWS),1)
$(BMP_DLL_BIN): $(BMP_RUNTIME_DLL) | $(BDIR)
	@echo "  CP      $@"
	@$(COPY_FILE) $(BMP_RUNTIME_DLL) $@
endif

# --- Compilation -------------------------------------------------------------

$(ODIR)/%.o: $(SDIR)/%.cpp | $(ODIR)
	-@$(MKDIR) $(@D)
	@echo "  CXX     $<"
	@$(CXX) $(CXXFLAGS) -MMD -MP -c -o $@ $<

$(ODIR)/tests/%.o: $(TDIR)/%.cpp | $(ODIR)/tests
	-@$(MKDIR) $(@D)
	@echo "  CXX     $<"
	@$(CXX) $(CXXFLAGS) -MMD -MP -c -o $@ $<

# --- Répertoires -------------------------------------------------------------

$(ODIR) $(BDIR) $(ODIR)/tests:
	-@$(MKDIR) $@

# --- Exécution ---------------------------------------------------------------

run: all
	$(RUN_PREFIX)$(TARGET)

rerun: clean run

test: $(TEST_RUNS)
	@echo "  Tests terminés."

# --- Nettoyage ---------------------------------------------------------------

ifeq ($(SHELL_POSIX),1)
clean:
	@echo "  RM      $(ODIR)"
	@rm -rf $(ODIR)

delete distclean: clean
	@echo "  RM      $(BDIR)"
	@rm -rf $(BDIR)
else
clean:
	@echo "  RM      $(ODIR)"
	@if exist $(ODIR) rmdir /s /q $(ODIR)

delete distclean: clean
	@echo "  RM      $(BDIR)"
	@if exist $(BDIR) rmdir /s /q $(BDIR)
endif

# --- Aide --------------------------------------------------------------------

help:
	@echo "Cibles disponibles :"
	@echo "  all        Compile $(TARGET) (défaut)"
	@echo "  run        Compile puis exécute le programme"
	@echo "  rerun      Recompile depuis zéro puis exécute"
	@echo "  test       Compile et exécute les tests de $(TDIR)/"
	@echo "  clean      Supprime les fichiers objets"
	@echo "  distclean  Supprime les objets et les binaires (alias : delete)"
	@echo "  help       Affiche cette aide"
	@echo ""
	@echo "Windows/MinGW : exécutables en .exe ; bmp_image_manager.dll est"
	@echo "copiée dans $(BDIR)/. Voir l'en-tête du Makefile pour l'installation."
	@echo "Cross-compilation : make CXX=x86_64-w64-mingw32-g++"

# --- Dépendances générées automatiquement ------------------------------------

-include $(DEPS)
