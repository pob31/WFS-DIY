# Automatically generated makefile, created by the Projucer
# Don't edit this file! Your changes will be overwritten when you re-save the Projucer project!

# build with "V=1" for verbose builds
ifeq ($(V), 1)
V_AT =
else
V_AT = @
endif

# (this disables dependency generation if multiple architectures are set)
DEPFLAGS := $(if $(word 2, $(TARGET_ARCH)), , -MMD)

ifndef PKG_CONFIG
  PKG_CONFIG=pkg-config
endif

ifndef STRIP
  STRIP=strip
endif

ifndef AR
  AR=ar
endif

ifndef CONFIG
  CONFIG=Debug
endif

JUCE_ARCH_LABEL := $(shell uname -m)

ifeq ($(CONFIG),Debug)
  JUCE_BINDIR := build
  JUCE_LIBDIR := build
  JUCE_OBJDIR := build/intermediate/Debug
  JUCE_OUTDIR := build

  ifeq ($(TARGET_ARCH),)
    TARGET_ARCH := 
  endif

  JUCE_CPPFLAGS := $(DEPFLAGS) "-DLINUX=1" "-DDEBUG=1" "-D_DEBUG=1" "-DJUCE_PROJUCER_VERSION=0x90006" "-DJUCE_MODULE_AVAILABLE_juce_audio_basics=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_devices=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_formats=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_processors=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_processors_headless=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_utils=1" "-DJUCE_MODULE_AVAILABLE_juce_core=1" "-DJUCE_MODULE_AVAILABLE_juce_data_structures=1" "-DJUCE_MODULE_AVAILABLE_juce_dsp=1" "-DJUCE_MODULE_AVAILABLE_juce_events=1" "-DJUCE_MODULE_AVAILABLE_juce_graphics=1" "-DJUCE_MODULE_AVAILABLE_juce_gui_basics=1" "-DJUCE_MODULE_AVAILABLE_juce_gui_extra=1" "-DJUCE_MODULE_AVAILABLE_juce_osc=1" "-DJUCE_MODULE_AVAILABLE_juce_simpleweb=1" "-DJUCE_MODULE_AVAILABLE_roli_blocks_basics=1" "-DJUCE_WEBVIEW_INTEROP_LIBRARY_VERSION=\"1.0.0\"" "-DJUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1" "-DJUCE_ASIO=1" "-DJUCE_ALSA=1" "-DJUCE_JACK=1" "-DJUCE_USE_ANDROID_OBOE=0" "-DJUCE_USE_OPUS=0" "-DJUCE_PLUGINHOST_LV2=0" "-DJUCE_PLUGINHOST_ARA=0" "-DJUCE_STRICT_REFCOUNTEDPOINTER=1" "-DJUCE_USE_WEBP=0" "-DJUCE_STANDALONE_APPLICATION=1" "-DSIMPLEWEB_SECURE_SUPPORTED=0" "-DWFS_GPU_NATIVE=1" "-DWFS_GPU_PLUGINS=1" "-DJUCER_LINUX_MAKE_6D53C8B4=1" "-DJUCE_APP_VERSION=1.0.0beta79" "-DJUCE_APP_VERSION_HEX=0x10000" $(shell $(PKG_CONFIG) --cflags $(shell ($(PKG_CONFIG) --exists webkit2gtk-4.1 && echo webkit2gtk-4.1) || echo webkit2gtk-4.0) alsa freetype2 fontconfig libcurl gtk+-x11-3.0 libudev) -pthread -I../../JuceLibraryCode -I../../ThirdParty/JUCE/modules -I../../ThirdParty -I../../ThirdParty/headtracker/host/libheadtracker/include -I../../ThirdParty/headtracker/firmware/common/protocol -I../../ThirdParty/hidapi -I../../ThirdParty/hidapi/hidapi -I../../ThirdParty/libmysofa/src/hrtf -I../../ThirdParty/zlib $(CPPFLAGS)
  JUCE_CPPFLAGS_APP :=  "-DJucePlugin_Build_VST=0" "-DJucePlugin_Build_VST3=0" "-DJucePlugin_Build_AU=0" "-DJucePlugin_Build_AUv3=0" "-DJucePlugin_Build_AAX=0" "-DJucePlugin_Build_Standalone=0" "-DJucePlugin_Build_Unity=0" "-DJucePlugin_Build_LV2=0"
  JUCE_TARGET_APP := WFS-DIY

  JUCE_CFLAGS += $(JUCE_CPPFLAGS) $(TARGET_ARCH) -g -ggdb -O0 $(CFLAGS)
  JUCE_CXXFLAGS += $(JUCE_CFLAGS) -std=c++17 $(CXXFLAGS)
  JUCE_LDFLAGS += $(TARGET_ARCH) -L$(JUCE_BINDIR) -L$(JUCE_LIBDIR) -L../../ThirdParty/juce_simpleweb/libs/Linux/${JUCE_ARCH_LABEL} $(shell $(PKG_CONFIG) --libs alsa freetype2 fontconfig libcurl libudev) -fvisibility=hidden -lrt -ldl -lpthread -lssl -lcrypto $(LDFLAGS)

  CLEANCMD = rm -rf $(JUCE_OUTDIR)/$(JUCE_TARGET_APP) $(JUCE_OBJDIR)
endif

ifeq ($(CONFIG),Release)
  JUCE_BINDIR := build
  JUCE_LIBDIR := build
  JUCE_OBJDIR := build/intermediate/Release
  JUCE_OUTDIR := build

  ifeq ($(TARGET_ARCH),)
    TARGET_ARCH := 
  endif

  JUCE_CPPFLAGS := $(DEPFLAGS) "-DLINUX=1" "-DNDEBUG=1" "-DJUCE_PROJUCER_VERSION=0x90006" "-DJUCE_MODULE_AVAILABLE_juce_audio_basics=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_devices=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_formats=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_processors=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_processors_headless=1" "-DJUCE_MODULE_AVAILABLE_juce_audio_utils=1" "-DJUCE_MODULE_AVAILABLE_juce_core=1" "-DJUCE_MODULE_AVAILABLE_juce_data_structures=1" "-DJUCE_MODULE_AVAILABLE_juce_dsp=1" "-DJUCE_MODULE_AVAILABLE_juce_events=1" "-DJUCE_MODULE_AVAILABLE_juce_graphics=1" "-DJUCE_MODULE_AVAILABLE_juce_gui_basics=1" "-DJUCE_MODULE_AVAILABLE_juce_gui_extra=1" "-DJUCE_MODULE_AVAILABLE_juce_osc=1" "-DJUCE_MODULE_AVAILABLE_juce_simpleweb=1" "-DJUCE_MODULE_AVAILABLE_roli_blocks_basics=1" "-DJUCE_WEBVIEW_INTEROP_LIBRARY_VERSION=\"1.0.0\"" "-DJUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1" "-DJUCE_ASIO=1" "-DJUCE_ALSA=1" "-DJUCE_JACK=1" "-DJUCE_USE_ANDROID_OBOE=0" "-DJUCE_USE_OPUS=0" "-DJUCE_PLUGINHOST_LV2=0" "-DJUCE_PLUGINHOST_ARA=0" "-DJUCE_STRICT_REFCOUNTEDPOINTER=1" "-DJUCE_USE_WEBP=0" "-DJUCE_STANDALONE_APPLICATION=1" "-DSIMPLEWEB_SECURE_SUPPORTED=0" "-DWFS_GPU_NATIVE=1" "-DWFS_GPU_PLUGINS=1" "-DJUCER_LINUX_MAKE_6D53C8B4=1" "-DJUCE_APP_VERSION=1.0.0beta79" "-DJUCE_APP_VERSION_HEX=0x10000" $(shell $(PKG_CONFIG) --cflags $(shell ($(PKG_CONFIG) --exists webkit2gtk-4.1 && echo webkit2gtk-4.1) || echo webkit2gtk-4.0) alsa freetype2 fontconfig libcurl gtk+-x11-3.0 libudev) -pthread -I../../JuceLibraryCode -I../../ThirdParty/JUCE/modules -I../../ThirdParty -I../../ThirdParty/headtracker/host/libheadtracker/include -I../../ThirdParty/headtracker/firmware/common/protocol -I../../ThirdParty/hidapi -I../../ThirdParty/hidapi/hidapi -I../../ThirdParty/libmysofa/src/hrtf -I../../ThirdParty/zlib $(CPPFLAGS)
  JUCE_CPPFLAGS_APP :=  "-DJucePlugin_Build_VST=0" "-DJucePlugin_Build_VST3=0" "-DJucePlugin_Build_AU=0" "-DJucePlugin_Build_AUv3=0" "-DJucePlugin_Build_AAX=0" "-DJucePlugin_Build_Standalone=0" "-DJucePlugin_Build_Unity=0" "-DJucePlugin_Build_LV2=0"
  JUCE_TARGET_APP := WFS-DIY

  JUCE_CFLAGS += $(JUCE_CPPFLAGS) $(TARGET_ARCH) -O3 $(CFLAGS)
  JUCE_CXXFLAGS += $(JUCE_CFLAGS) -std=c++17 $(CXXFLAGS)
  JUCE_LDFLAGS += $(TARGET_ARCH) -L$(JUCE_BINDIR) -L$(JUCE_LIBDIR) -L../../ThirdParty/juce_simpleweb/libs/Linux/${JUCE_ARCH_LABEL} $(shell $(PKG_CONFIG) --libs alsa freetype2 fontconfig libcurl libudev) -fvisibility=hidden -lrt -ldl -lpthread -lssl -lcrypto $(LDFLAGS)

  CLEANCMD = rm -rf $(JUCE_OUTDIR)/$(JUCE_TARGET_APP) $(JUCE_OBJDIR)
endif

OBJECTS_APP := \
  $(JUCE_OBJDIR)/TreeParameterStore_c55a85fb.o \
  $(JUCE_OBJDIR)/XmlPersistence_d407010d.o \
  $(JUCE_OBJDIR)/WFSValueTreeState_73cc0cca.o \
  $(JUCE_OBJDIR)/WFSFileManager_910393b3.o \
  $(JUCE_OBJDIR)/EffectsSendMatrixShim_88f489a4.o \
  $(JUCE_OBJDIR)/SendMatrixComponent_28576d4a.o \
  $(JUCE_OBJDIR)/NetworkLogWindow_80b93fa3.o \
  $(JUCE_OBJDIR)/MCPUndoOverlay_f8f9deaf.o \
  $(JUCE_OBJDIR)/MCPHistoryWindow_1129207.o \
  $(JUCE_OBJDIR)/OutputArrayHelperWindow_6dcb4bc3.o \
  $(JUCE_OBJDIR)/AudioInterfaceWindow_f176b730.o \
  $(JUCE_OBJDIR)/PatchMatrixShim_1e35ae8f.o \
  $(JUCE_OBJDIR)/PatchMatrixComponent_3d54aeb.o \
  $(JUCE_OBJDIR)/AudioPatchTab_4fba5830.o \
  $(JUCE_OBJDIR)/ArrayCalcReader_43cd4d29.o \
  $(JUCE_OBJDIR)/ArrayGeometryCalculator_9da01084.o \
  $(JUCE_OBJDIR)/LocalizationManager_cd7d45c7.o \
  $(JUCE_OBJDIR)/OSCConnection_e11ce5d.o \
  $(JUCE_OBJDIR)/OSCRateLimiter_84b2b600.o \
  $(JUCE_OBJDIR)/OSCLogger_524110f.o \
  $(JUCE_OBJDIR)/OSCMessageBuilder_d95fd113.o \
  $(JUCE_OBJDIR)/OSCMessageRouter_d5ec64db.o \
  $(JUCE_OBJDIR)/OSCParameterBounds_6ab619e9.o \
  $(JUCE_OBJDIR)/OSCIngestQueue_8dc1cfe5.o \
  $(JUCE_OBJDIR)/TrackingIngestQueue_bab31329.o \
  $(JUCE_OBJDIR)/OSCManager_ce19fc58.o \
  $(JUCE_OBJDIR)/OSCReceiverWithSenderIP_483eaf83.o \
  $(JUCE_OBJDIR)/OSCTCPReceiver_3c158648.o \
  $(JUCE_OBJDIR)/OSCQueryServer_604ad0d6.o \
  $(JUCE_OBJDIR)/TrackingOSCReceiver_8ed4cb7.o \
  $(JUCE_OBJDIR)/TrackingPSNReceiver_a269fe83.o \
  $(JUCE_OBJDIR)/RTTrPDecoder_3f4ea27e.o \
  $(JUCE_OBJDIR)/TrackingRTTrPReceiver_b5859348.o \
  $(JUCE_OBJDIR)/TrackingMQTTReceiver_2e949d4.o \
  $(JUCE_OBJDIR)/MCPLogger_2a5b9495.o \
  $(JUCE_OBJDIR)/MCPChangeRecords_7b85d714.o \
  $(JUCE_OBJDIR)/MCPUndoEngine_c559304b.o \
  $(JUCE_OBJDIR)/MCPTierEnforcement_c6e91660.o \
  $(JUCE_OBJDIR)/MCPOSCQueryAuditor_f9f00b9a.o \
  $(JUCE_OBJDIR)/MCPToolRegistry_8cbe239d.o \
  $(JUCE_OBJDIR)/MCPDispatcher_7ec1700f.o \
  $(JUCE_OBJDIR)/MCPTransport_1a35fccb.o \
  $(JUCE_OBJDIR)/MCPServer_9ddbbcc8.o \
  $(JUCE_OBJDIR)/MCPGeneratedToolLoader_a9aa861f.o \
  $(JUCE_OBJDIR)/MCPResourceRegistry_51c38b93.o \
  $(JUCE_OBJDIR)/MCPPromptRegistry_dfc30a9.o \
  $(JUCE_OBJDIR)/MCPParameterRegistry_efa6b86b.o \
  $(JUCE_OBJDIR)/TouchInjector_70c28ea0.o \
  $(JUCE_OBJDIR)/TouchPanelRegistry_d5df003f.o \
  $(JUCE_OBJDIR)/HidApiPlatform_aec62187.o \
  $(JUCE_OBJDIR)/htk_crc16_6a5f508e.o \
  $(JUCE_OBJDIR)/htk_cobs_b86ba92.o \
  $(JUCE_OBJDIR)/htk_frame_911ca02.o \
  $(JUCE_OBJDIR)/parser_2c79f2bb.o \
  $(JUCE_OBJDIR)/orientation_e8eb8d7e.o \
  $(JUCE_OBJDIR)/commands_610626e4.o \
  $(JUCE_OBJDIR)/transport_2b9c2497.o \
  $(JUCE_OBJDIR)/client_a7a5f467.o \
  $(JUCE_OBJDIR)/stabilizer_8e603b1f.o \
  $(JUCE_OBJDIR)/wfs_sqlite3_f68cfaae.o \
  $(JUCE_OBJDIR)/reader_1d246e69.o \
  $(JUCE_OBJDIR)/check_f50bc26c.o \
  $(JUCE_OBJDIR)/spherical_7f9a4701.o \
  $(JUCE_OBJDIR)/lookup_d7296d60.o \
  $(JUCE_OBJDIR)/tools_84d8be7f.o \
  $(JUCE_OBJDIR)/kdtree_3247251d.o \
  $(JUCE_OBJDIR)/neighbors_5fc26765.o \
  $(JUCE_OBJDIR)/interpolate_988ce5.o \
  $(JUCE_OBJDIR)/resample_228bc083.o \
  $(JUCE_OBJDIR)/loudness_a311b48f.o \
  $(JUCE_OBJDIR)/minphase_b6ed724f.o \
  $(JUCE_OBJDIR)/easy_e9ed0e28.o \
  $(JUCE_OBJDIR)/cache_e8ffd666.o \
  $(JUCE_OBJDIR)/superblock_73532cee.o \
  $(JUCE_OBJDIR)/dataobject_a2868ca5.o \
  $(JUCE_OBJDIR)/btree_c5298f0e.o \
  $(JUCE_OBJDIR)/fractalhead_d62afd5f.o \
  $(JUCE_OBJDIR)/gunzip_16abbc9d.o \
  $(JUCE_OBJDIR)/gcol_2efbd235.o \
  $(JUCE_OBJDIR)/speex_resampler_b1e9b46a.o \
  $(JUCE_OBJDIR)/adler32_ee928bf6.o \
  $(JUCE_OBJDIR)/crc32_aae7e2b4.o \
  $(JUCE_OBJDIR)/inflate_6d3d0988.o \
  $(JUCE_OBJDIR)/inftrees_fdc6007d.o \
  $(JUCE_OBJDIR)/inffast_62ffb9be.o \
  $(JUCE_OBJDIR)/zutil_71beb4bd.o \
  $(JUCE_OBJDIR)/uncompr_c7858f0b.o \
  $(JUCE_OBJDIR)/Main_90ebc5c2.o \
  $(JUCE_OBJDIR)/MainComponent_a6ffb4a5.o \
  $(JUCE_OBJDIR)/WFSLogger_60115195.o \
  $(JUCE_OBJDIR)/WFSCalculationEngine_480062fe.o \
  $(JUCE_OBJDIR)/CudaWfsBackend_8c566f57.o \
  $(JUCE_OBJDIR)/HipWfsBackend_eb0bb651.o \
  $(JUCE_OBJDIR)/CudaObBackend_96601b04.o \
  $(JUCE_OBJDIR)/HipObBackend_4c90cca.o \
  $(JUCE_OBJDIR)/CudaIrBackend_7a6849ee.o \
  $(JUCE_OBJDIR)/HipIrBackend_e8d13bb4.o \
  $(JUCE_OBJDIR)/CudaFdnBackend_891dc3eb.o \
  $(JUCE_OBJDIR)/HipFdnBackend_e7d30ae5.o \
  $(JUCE_OBJDIR)/CudaSdnBackend_16100fe.o \
  $(JUCE_OBJDIR)/HipSdnBackend_601647f8.o \
  $(JUCE_OBJDIR)/BinaryData_ce4232d4.o \
  $(JUCE_OBJDIR)/include_juce_audio_basics_8a4e984a.o \
  $(JUCE_OBJDIR)/include_juce_audio_devices_63111d02.o \
  $(JUCE_OBJDIR)/include_juce_audio_formats_15f82001.o \
  $(JUCE_OBJDIR)/include_juce_audio_formats_flac_1_32fae422.o \
  $(JUCE_OBJDIR)/include_juce_audio_formats_flac_2_32fae7e3.o \
  $(JUCE_OBJDIR)/include_juce_audio_formats_ogg_ccb28111.o \
  $(JUCE_OBJDIR)/include_juce_audio_formats_opus_ca23cec7.o \
  $(JUCE_OBJDIR)/include_juce_audio_formats_opusfile_c2979c43.o \
  $(JUCE_OBJDIR)/include_juce_audio_processors_10c03666.o \
  $(JUCE_OBJDIR)/include_juce_audio_processors_headless_1902bafc.o \
  $(JUCE_OBJDIR)/include_juce_audio_processors_headless_ara_8deeb88d.o \
  $(JUCE_OBJDIR)/include_juce_audio_processors_headless_lv2_libs_36180e32.o \
  $(JUCE_OBJDIR)/include_juce_audio_utils_9f9fb2d6.o \
  $(JUCE_OBJDIR)/include_juce_core_f26d17db.o \
  $(JUCE_OBJDIR)/include_juce_core_CompilationTime_9257742c.o \
  $(JUCE_OBJDIR)/include_juce_core_zlib_ac61cd39.o \
  $(JUCE_OBJDIR)/include_juce_data_structures_7471b1e3.o \
  $(JUCE_OBJDIR)/include_juce_dsp_aeb2060f.o \
  $(JUCE_OBJDIR)/include_juce_events_fd7d695.o \
  $(JUCE_OBJDIR)/include_juce_graphics_f817e147.o \
  $(JUCE_OBJDIR)/include_juce_graphics_Harfbuzz_60c52ba2.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libjpg_1_ce62d530.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libjpg_2_ce62d8f1.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libjpg_3_ce62dcb2.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libpng_6e070086.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_dec_356f296c.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_dec_df80faee.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_dec_avx2_258a73aa.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_dec_sse41_3dcad1b1.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_enc_df9329c6.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_enc_avx2_503bcbd2.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_enc_sse41_69447e89.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_enc_35815844.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_sharpyuv_ee7d37d0.o \
  $(JUCE_OBJDIR)/include_juce_graphics_libwebp_utils_339e1d1b.o \
  $(JUCE_OBJDIR)/include_juce_graphics_lunasvg_92e75770.o \
  $(JUCE_OBJDIR)/include_juce_graphics_Sheenbidi_c310974d.o \
  $(JUCE_OBJDIR)/include_juce_gui_basics_e3f79785.o \
  $(JUCE_OBJDIR)/include_juce_gui_basics_2_153c9db8.o \
  $(JUCE_OBJDIR)/include_juce_gui_basics_3_154ab539.o \
  $(JUCE_OBJDIR)/include_juce_gui_basics_4_1558ccba.o \
  $(JUCE_OBJDIR)/include_juce_gui_basics_5_1566e43b.o \
  $(JUCE_OBJDIR)/include_juce_gui_extra_6dee1c1a.o \
  $(JUCE_OBJDIR)/include_juce_osc_f3df604d.o \
  $(JUCE_OBJDIR)/include_juce_simpleweb_acec7570.o \
  $(JUCE_OBJDIR)/include_juce_simpleweb2_f0c24e8c.o \
  $(JUCE_OBJDIR)/include_roli_blocks_basics_d47281b9.o \

.PHONY: clean all strip

all : $(JUCE_OUTDIR)/$(JUCE_TARGET_APP)

$(JUCE_OUTDIR)/$(JUCE_TARGET_APP) : $(OBJECTS_APP) $(JUCE_OBJDIR)/execinfo.cmd $(RESOURCES)
	@command -v $(PKG_CONFIG) >/dev/null 2>&1 || { echo >&2 "pkg-config not installed. Please, install it."; exit 1; }
	@$(PKG_CONFIG) --print-errors alsa freetype2 fontconfig libcurl libudev
	@echo Linking "WFS-DIY - App"
	-$(V_AT)mkdir -p $(JUCE_BINDIR)
	-$(V_AT)mkdir -p $(JUCE_LIBDIR)
	-$(V_AT)mkdir -p $(JUCE_OUTDIR)
	$(V_AT)$(CXX) -o $(JUCE_OUTDIR)/$(JUCE_TARGET_APP) $(OBJECTS_APP) $(JUCE_LDFLAGS) $(shell cat $(JUCE_OBJDIR)/execinfo.cmd) $(JUCE_LDFLAGS_APP) $(RESOURCES) $(TARGET_ARCH)

$(JUCE_OBJDIR)/TreeParameterStore_c55a85fb.o: ../../spatcore/control/state/TreeParameterStore.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TreeParameterStore.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/XmlPersistence_d407010d.o: ../../spatcore/control/state/XmlPersistence.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling XmlPersistence.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/WFSValueTreeState_73cc0cca.o: ../../Source/Parameters/WFSValueTreeState.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling WFSValueTreeState.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/WFSFileManager_910393b3.o: ../../Source/Parameters/WFSFileManager.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling WFSFileManager.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/EffectsSendMatrixShim_88f489a4.o: ../../Source/gui/effects/EffectsSendMatrixShim.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling EffectsSendMatrixShim.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/SendMatrixComponent_28576d4a.o: ../../spatcore/ui/sends/SendMatrixComponent.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling SendMatrixComponent.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/NetworkLogWindow_80b93fa3.o: ../../Source/gui/NetworkLogWindow.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling NetworkLogWindow.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPUndoOverlay_f8f9deaf.o: ../../Source/gui/MCPUndoOverlay.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPUndoOverlay.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPHistoryWindow_1129207.o: ../../Source/gui/MCPHistoryWindow.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPHistoryWindow.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OutputArrayHelperWindow_6dcb4bc3.o: ../../Source/gui/OutputArrayHelperWindow.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OutputArrayHelperWindow.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/AudioInterfaceWindow_f176b730.o: ../../Source/gui/AudioInterfaceWindow.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling AudioInterfaceWindow.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/PatchMatrixShim_1e35ae8f.o: ../../Source/gui/PatchMatrixShim.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling PatchMatrixShim.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/PatchMatrixComponent_3d54aeb.o: ../../spatcore/ui/patch/PatchMatrixComponent.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling PatchMatrixComponent.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/AudioPatchTab_4fba5830.o: ../../Source/gui/AudioPatchTab.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling AudioPatchTab.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/ArrayCalcReader_43cd4d29.o: ../../Source/Helpers/SystemImport/ArrayCalcReader.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling ArrayCalcReader.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/ArrayGeometryCalculator_9da01084.o: ../../Source/Helpers/ArrayGeometryCalculator.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling ArrayGeometryCalculator.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/LocalizationManager_cd7d45c7.o: ../../Source/Localization/LocalizationManager.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling LocalizationManager.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCConnection_e11ce5d.o: ../../Source/Network/OSCConnection.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCConnection.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCRateLimiter_84b2b600.o: ../../spatcore/control/osc/OSCRateLimiter.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCRateLimiter.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCLogger_524110f.o: ../../Source/Network/OSCLogger.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCLogger.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCMessageBuilder_d95fd113.o: ../../Source/Network/OSCMessageBuilder.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCMessageBuilder.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCMessageRouter_d5ec64db.o: ../../Source/Network/OSCMessageRouter.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCMessageRouter.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCParameterBounds_6ab619e9.o: ../../Source/Network/OSCParameterBounds.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCParameterBounds.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCIngestQueue_8dc1cfe5.o: ../../spatcore/control/osc/OSCIngestQueue.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCIngestQueue.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/TrackingIngestQueue_bab31329.o: ../../spatcore/control/osc/TrackingIngestQueue.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TrackingIngestQueue.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCManager_ce19fc58.o: ../../Source/Network/OSCManager.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCManager.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCReceiverWithSenderIP_483eaf83.o: ../../spatcore/control/osc/OSCReceiverWithSenderIP.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCReceiverWithSenderIP.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCTCPReceiver_3c158648.o: ../../spatcore/control/osc/OSCTCPReceiver.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCTCPReceiver.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/OSCQueryServer_604ad0d6.o: ../../Source/Network/OSCQueryServer.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling OSCQueryServer.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/TrackingOSCReceiver_8ed4cb7.o: ../../Source/Network/TrackingOSCReceiver.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TrackingOSCReceiver.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/TrackingPSNReceiver_a269fe83.o: ../../Source/Network/TrackingPSNReceiver.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TrackingPSNReceiver.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/RTTrPDecoder_3f4ea27e.o: ../../Source/Network/RTTrPDecoder.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling RTTrPDecoder.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/TrackingRTTrPReceiver_b5859348.o: ../../Source/Network/TrackingRTTrPReceiver.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TrackingRTTrPReceiver.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/TrackingMQTTReceiver_2e949d4.o: ../../Source/Network/TrackingMQTTReceiver.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TrackingMQTTReceiver.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPLogger_2a5b9495.o: ../../Source/Network/MCP/MCPLogger.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPLogger.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPChangeRecords_7b85d714.o: ../../spatcore/control/mcp/MCPChangeRecords.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPChangeRecords.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPUndoEngine_c559304b.o: ../../Source/Network/MCP/MCPUndoEngine.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPUndoEngine.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPTierEnforcement_c6e91660.o: ../../spatcore/control/mcp/MCPTierEnforcement.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPTierEnforcement.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPOSCQueryAuditor_f9f00b9a.o: ../../Source/Network/MCP/MCPOSCQueryAuditor.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPOSCQueryAuditor.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPToolRegistry_8cbe239d.o: ../../spatcore/control/mcp/MCPToolRegistry.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPToolRegistry.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPDispatcher_7ec1700f.o: ../../spatcore/control/mcp/MCPDispatcher.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPDispatcher.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPTransport_1a35fccb.o: ../../spatcore/control/mcp/MCPTransport.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPTransport.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPServer_9ddbbcc8.o: ../../Source/Network/MCP/MCPServer.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPServer.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPGeneratedToolLoader_a9aa861f.o: ../../Source/Network/MCP/MCPGeneratedToolLoader.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPGeneratedToolLoader.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPResourceRegistry_51c38b93.o: ../../spatcore/control/mcp/MCPResourceRegistry.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPResourceRegistry.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPPromptRegistry_dfc30a9.o: ../../spatcore/control/mcp/MCPPromptRegistry.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPPromptRegistry.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MCPParameterRegistry_efa6b86b.o: ../../Source/Network/MCP/MCPParameterRegistry.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MCPParameterRegistry.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/TouchInjector_70c28ea0.o: ../../spatcore/controllers/touch/TouchInjector.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TouchInjector.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/TouchPanelRegistry_d5df003f.o: ../../spatcore/controllers/touch/TouchPanelRegistry.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling TouchPanelRegistry.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/HidApiPlatform_aec62187.o: ../../ThirdParty/hidapi/HidApiPlatform.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling HidApiPlatform.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/htk_crc16_6a5f508e.o: ../../ThirdParty/headtracker/firmware/common/protocol/htk_crc16.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling htk_crc16.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/htk_cobs_b86ba92.o: ../../ThirdParty/headtracker/firmware/common/protocol/htk_cobs.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling htk_cobs.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/htk_frame_911ca02.o: ../../ThirdParty/headtracker/firmware/common/protocol/htk_frame.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling htk_frame.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/parser_2c79f2bb.o: ../../ThirdParty/headtracker/host/libheadtracker/src/parser.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling parser.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/orientation_e8eb8d7e.o: ../../ThirdParty/headtracker/host/libheadtracker/src/orientation.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling orientation.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/commands_610626e4.o: ../../ThirdParty/headtracker/host/libheadtracker/src/commands.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling commands.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/transport_2b9c2497.o: ../../ThirdParty/headtracker/host/libheadtracker/src/transport.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling transport.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/client_a7a5f467.o: ../../ThirdParty/headtracker/host/libheadtracker/src/client.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling client.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/stabilizer_8e603b1f.o: ../../ThirdParty/headtracker/host/libheadtracker/src/stabilizer.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling stabilizer.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/wfs_sqlite3_f68cfaae.o: ../../ThirdParty/sqlite/wfs_sqlite3.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling wfs_sqlite3.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/reader_1d246e69.o: ../../ThirdParty/libmysofa/src/hrtf/reader.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling reader.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/check_f50bc26c.o: ../../ThirdParty/libmysofa/src/hrtf/check.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling check.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/spherical_7f9a4701.o: ../../ThirdParty/libmysofa/src/hrtf/spherical.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling spherical.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/lookup_d7296d60.o: ../../ThirdParty/libmysofa/src/hrtf/lookup.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling lookup.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/tools_84d8be7f.o: ../../ThirdParty/libmysofa/src/hrtf/tools.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling tools.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/kdtree_3247251d.o: ../../ThirdParty/libmysofa/src/hrtf/kdtree.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling kdtree.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/neighbors_5fc26765.o: ../../ThirdParty/libmysofa/src/hrtf/neighbors.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling neighbors.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/interpolate_988ce5.o: ../../ThirdParty/libmysofa/src/hrtf/interpolate.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling interpolate.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/resample_228bc083.o: ../../ThirdParty/libmysofa/src/hrtf/resample.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling resample.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/loudness_a311b48f.o: ../../ThirdParty/libmysofa/src/hrtf/loudness.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling loudness.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/minphase_b6ed724f.o: ../../ThirdParty/libmysofa/src/hrtf/minphase.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling minphase.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/easy_e9ed0e28.o: ../../ThirdParty/libmysofa/src/hrtf/easy.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling easy.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/cache_e8ffd666.o: ../../ThirdParty/libmysofa/src/hrtf/cache.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling cache.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/superblock_73532cee.o: ../../ThirdParty/libmysofa/src/hdf/superblock.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling superblock.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/dataobject_a2868ca5.o: ../../ThirdParty/libmysofa/src/hdf/dataobject.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling dataobject.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/btree_c5298f0e.o: ../../ThirdParty/libmysofa/src/hdf/btree.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling btree.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/fractalhead_d62afd5f.o: ../../ThirdParty/libmysofa/src/hdf/fractalhead.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling fractalhead.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/gunzip_16abbc9d.o: ../../ThirdParty/libmysofa/src/hdf/gunzip.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling gunzip.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/gcol_2efbd235.o: ../../ThirdParty/libmysofa/src/hdf/gcol.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling gcol.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/speex_resampler_b1e9b46a.o: ../../ThirdParty/libmysofa/src/resampler/speex_resampler.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling speex_resampler.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/adler32_ee928bf6.o: ../../ThirdParty/zlib/adler32.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling adler32.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/crc32_aae7e2b4.o: ../../ThirdParty/zlib/crc32.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling crc32.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/inflate_6d3d0988.o: ../../ThirdParty/zlib/inflate.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling inflate.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/inftrees_fdc6007d.o: ../../ThirdParty/zlib/inftrees.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling inftrees.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/inffast_62ffb9be.o: ../../ThirdParty/zlib/inffast.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling inffast.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/zutil_71beb4bd.o: ../../ThirdParty/zlib/zutil.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling zutil.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/uncompr_c7858f0b.o: ../../ThirdParty/zlib/uncompr.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling uncompr.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/Main_90ebc5c2.o: ../../Source/Main.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling Main.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/MainComponent_a6ffb4a5.o: ../../Source/MainComponent.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling MainComponent.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/WFSLogger_60115195.o: ../../Source/WFSLogger.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling WFSLogger.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/WFSCalculationEngine_480062fe.o: ../../Source/DSP/WFSCalculationEngine.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling WFSCalculationEngine.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/CudaWfsBackend_8c566f57.o: ../../spatcore/gpu/CudaWfsBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling CudaWfsBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/HipWfsBackend_eb0bb651.o: ../../spatcore/gpu/HipWfsBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling HipWfsBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/CudaObBackend_96601b04.o: ../../spatcore/gpu/CudaObBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling CudaObBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/HipObBackend_4c90cca.o: ../../spatcore/gpu/HipObBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling HipObBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/CudaIrBackend_7a6849ee.o: ../../spatcore/gpu/CudaIrBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling CudaIrBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/HipIrBackend_e8d13bb4.o: ../../spatcore/gpu/HipIrBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling HipIrBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/CudaFdnBackend_891dc3eb.o: ../../spatcore/gpu/CudaFdnBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling CudaFdnBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/HipFdnBackend_e7d30ae5.o: ../../spatcore/gpu/HipFdnBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling HipFdnBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/CudaSdnBackend_16100fe.o: ../../spatcore/gpu/CudaSdnBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling CudaSdnBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/HipSdnBackend_601647f8.o: ../../spatcore/gpu/HipSdnBackend.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling HipSdnBackend.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/BinaryData_ce4232d4.o: ../../JuceLibraryCode/BinaryData.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling BinaryData.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_basics_8a4e984a.o: ../../JuceLibraryCode/include_juce_audio_basics.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_basics.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_devices_63111d02.o: ../../JuceLibraryCode/include_juce_audio_devices.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_devices.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_formats_15f82001.o: ../../JuceLibraryCode/include_juce_audio_formats.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_formats.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_formats_flac_1_32fae422.o: ../../JuceLibraryCode/include_juce_audio_formats_flac_1.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_formats_flac_1.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_formats_flac_2_32fae7e3.o: ../../JuceLibraryCode/include_juce_audio_formats_flac_2.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_formats_flac_2.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_formats_ogg_ccb28111.o: ../../JuceLibraryCode/include_juce_audio_formats_ogg.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_formats_ogg.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_formats_opus_ca23cec7.o: ../../JuceLibraryCode/include_juce_audio_formats_opus.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_formats_opus.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_formats_opusfile_c2979c43.o: ../../JuceLibraryCode/include_juce_audio_formats_opusfile.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_formats_opusfile.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_processors_10c03666.o: ../../JuceLibraryCode/include_juce_audio_processors.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_processors.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_processors_headless_1902bafc.o: ../../JuceLibraryCode/include_juce_audio_processors_headless.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_processors_headless.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_processors_headless_ara_8deeb88d.o: ../../JuceLibraryCode/include_juce_audio_processors_headless_ara.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_processors_headless_ara.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_processors_headless_lv2_libs_36180e32.o: ../../JuceLibraryCode/include_juce_audio_processors_headless_lv2_libs.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_processors_headless_lv2_libs.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_audio_utils_9f9fb2d6.o: ../../JuceLibraryCode/include_juce_audio_utils.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_audio_utils.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_core_f26d17db.o: ../../JuceLibraryCode/include_juce_core.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_core.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_core_CompilationTime_9257742c.o: ../../JuceLibraryCode/include_juce_core_CompilationTime.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_core_CompilationTime.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_core_zlib_ac61cd39.o: ../../JuceLibraryCode/include_juce_core_zlib.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_core_zlib.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_data_structures_7471b1e3.o: ../../JuceLibraryCode/include_juce_data_structures.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_data_structures.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_dsp_aeb2060f.o: ../../JuceLibraryCode/include_juce_dsp.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_dsp.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_events_fd7d695.o: ../../JuceLibraryCode/include_juce_events.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_events.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_f817e147.o: ../../JuceLibraryCode/include_juce_graphics.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_Harfbuzz_60c52ba2.o: ../../JuceLibraryCode/include_juce_graphics_Harfbuzz.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_Harfbuzz.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libjpg_1_ce62d530.o: ../../JuceLibraryCode/include_juce_graphics_libjpg_1.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libjpg_1.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libjpg_2_ce62d8f1.o: ../../JuceLibraryCode/include_juce_graphics_libjpg_2.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libjpg_2.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libjpg_3_ce62dcb2.o: ../../JuceLibraryCode/include_juce_graphics_libjpg_3.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libjpg_3.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libpng_6e070086.o: ../../JuceLibraryCode/include_juce_graphics_libpng.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libpng.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_dec_356f296c.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_dec.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_dec.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_dec_df80faee.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_dsp_dec.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_dsp_dec.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_dec_avx2_258a73aa.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_dsp_dec_avx2.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_dsp_dec_avx2.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_dec_sse41_3dcad1b1.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_dsp_dec_sse41.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_dsp_dec_sse41.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_enc_df9329c6.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_dsp_enc.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_dsp_enc.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_enc_avx2_503bcbd2.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_dsp_enc_avx2.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_dsp_enc_avx2.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_dsp_enc_sse41_69447e89.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_dsp_enc_sse41.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_dsp_enc_sse41.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_enc_35815844.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_enc.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_enc.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_sharpyuv_ee7d37d0.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_sharpyuv.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_sharpyuv.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_libwebp_utils_339e1d1b.o: ../../JuceLibraryCode/include_juce_graphics_libwebp_utils.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_libwebp_utils.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_lunasvg_92e75770.o: ../../JuceLibraryCode/include_juce_graphics_lunasvg.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_lunasvg.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_graphics_Sheenbidi_c310974d.o: ../../JuceLibraryCode/include_juce_graphics_Sheenbidi.c
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_graphics_Sheenbidi.c"
	$(V_AT)$(CC) $(JUCE_CFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_gui_basics_e3f79785.o: ../../JuceLibraryCode/include_juce_gui_basics.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_gui_basics.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_gui_basics_2_153c9db8.o: ../../JuceLibraryCode/include_juce_gui_basics_2.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_gui_basics_2.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_gui_basics_3_154ab539.o: ../../JuceLibraryCode/include_juce_gui_basics_3.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_gui_basics_3.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_gui_basics_4_1558ccba.o: ../../JuceLibraryCode/include_juce_gui_basics_4.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_gui_basics_4.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_gui_basics_5_1566e43b.o: ../../JuceLibraryCode/include_juce_gui_basics_5.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_gui_basics_5.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_gui_extra_6dee1c1a.o: ../../JuceLibraryCode/include_juce_gui_extra.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_gui_extra.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_osc_f3df604d.o: ../../JuceLibraryCode/include_juce_osc.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_osc.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_simpleweb_acec7570.o: ../../JuceLibraryCode/include_juce_simpleweb.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_simpleweb.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_juce_simpleweb2_f0c24e8c.o: ../../JuceLibraryCode/include_juce_simpleweb2.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_juce_simpleweb2.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/include_roli_blocks_basics_d47281b9.o: ../../JuceLibraryCode/include_roli_blocks_basics.cpp
	-$(V_AT)mkdir -p $(@D)
	@echo "Compiling include_roli_blocks_basics.cpp"
	$(V_AT)$(CXX) $(JUCE_CXXFLAGS) $(JUCE_CPPFLAGS_APP) $(JUCE_CFLAGS_APP) -o "$@" -c "$<"

$(JUCE_OBJDIR)/execinfo.cmd:
	-$(V_AT)mkdir -p $(@D)
	-@if [ -z "$(V_AT)" ]; then echo "Checking if we need to link libexecinfo"; fi
	$(V_AT)printf "int main() { return 0; }" | $(CXX) -x c++ -o $(@D)/execinfo.x -lexecinfo - >/dev/null 2>&1 && printf -- "-lexecinfo" > "$@" || touch "$@"

$(JUCE_OBJDIR)/cxxfs.cmd:
	-$(V_AT)mkdir -p $(@D)
	-@if [ -z "$(V_AT)" ]; then echo "Checking if we need to link stdc++fs"; fi
	$(V_AT)printf "int main() { return 0; }" | $(CXX) -x c++ -o $(@D)/cxxfs.x -lstdc++fs - >/dev/null 2>&1 && printf -- "-lstdc++fs" > "$@" || touch "$@"

clean:
	@echo Cleaning WFS-DIY
	$(V_AT)$(CLEANCMD)

strip:
	@echo Stripping WFS-DIY
	-$(V_AT)$(STRIP) --strip-unneeded $(JUCE_OUTDIR)/$(JUCE_TARGET_APP)

-include $(OBJECTS_APP:%.o=%.d)
