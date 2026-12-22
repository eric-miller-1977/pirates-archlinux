####################################################
# PS2 Makefile generated for GNU Make by ProDG VSI #
####################################################

.SILENT:
.SUFFIXES:
.SUFFIXES: .c .cpp .cxx .cc .s .asm .dsm

OUTDIR = ./DebugGNU
INTDIR = ./DebugGNU

LIBS=\

AS=ps2cc
AS_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -c\
	-fdevstudio\

DVP=ps2cc
DVP_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -fdevstudio -c\

CC=ps2cc
CC_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -c\
	-fdevstudio\
	-MMD\
	-mvu0-use-vf0-vf31\
	-mno-check-zero-division\
	-ffast-math\
	-Wall\
	-Wno-uninitialized\
	-Wno-switch\
	-Wno-parentheses\
	-Wpromote-doubles\
	-Wsoftware-math-library\
	-G0\

CXX=ps2cc
CXX_FLAGS=\
	-D_DEBUG\
	-DSN_TARGET_PS2\
	-DPS2\
	-DNO_TIMELOCK\
	-I"../../NiSystem"\
	-I"../../NiSystem/PS2"\
	-I"../../NiMain"\
	-I"../../NiMain/PS2"\
	-I"C:/usr/local/sce/ee/include"\
	-I"C:/usr/local/sce/common/include"\
	-I".."\
	-I. -c\
	-fdevstudio\
	-MMD\
	-mvu0-use-vf0-vf31\
	-mno-check-zero-division\
	-fno-rtti\
	-ffast-math\
	-Wall\
	-Wno-uninitialized\
	-Wno-switch\
	-Wno-reorder\
	-Wno-parentheses\
	-Wpromote-doubles\
	-Wsoftware-math-library\
	-G0\

AR=snarl

OBJS=\
	"./DebugGNU/NiPS2BltSourceData.obj"\
	"./DebugGNU/NiPS2Blur.obj"\
	"./DebugGNU/NiPS2CodeStitch.obj"\
	"./DebugGNU/NiPS2Control.obj"\
	"./DebugGNU/NiPS2Dma.obj"\
	"./DebugGNU/NiPS2DmaPacket.obj"\
	"./DebugGNU/NiPS2FreePriQueue.obj"\
	"./DebugGNU/NiPS2GeometryStreamer.obj"\
	"./DebugGNU/NiPS2GifDma.obj"\
	"./DebugGNU/NiPS2PackedVertexParams.obj"\
	"./DebugGNU/NiPS2PackStrips.obj"\
	"./DebugGNU/NiPS2PaletteData.obj"\
	"./DebugGNU/NiPS2PaletteData4Bit.obj"\
	"./DebugGNU/NiPS2PaletteData8Bit.obj"\
	"./DebugGNU/NiPS2PrePackedBuffers.obj"\
	"./DebugGNU/NiPS2PrePackedPass.obj"\
	"./DebugGNU/NiPS2RenderData.obj"\
	"./DebugGNU/NiPS2RenderedTextureData.obj"\
	"./DebugGNU/NiPS2Renderer.obj"\
	"./DebugGNU/NiPS2RendererSDM.obj"\
	"./DebugGNU/NiPS2ScreenPoly.obj"\
	"./DebugGNU/NiPS2ScreenShot.obj"\
	"./DebugGNU/NiPS2SourceTextureData.obj"\
	"./DebugGNU/NiPS2TextureData.obj"\
	"./DebugGNU/NiPS2ThreePassTextureData.obj"\
	"./DebugGNU/NiPS2UsedVramMap.obj"\
	"./DebugGNU/NiPS2VertexFormat.obj"\
	"./DebugGNU/NiPS2VifDma.obj"\
	"./DebugGNU/NiPS2VramBltTxfr.obj"\
	"./DebugGNU/NiPS2VramManager.obj"\
	"./DebugGNU/NiPS2VramSrcTxfr.obj"\
	"./DebugGNU/NiPS2VramTxfr.obj"\
	"./DebugGNU/NiClip.obj"\
	"./DebugGNU/NiFog.obj"\
	"./DebugGNU/NiLights.obj"\
	"./DebugGNU/NiLines.obj"\
	"./DebugGNU/NiParticle.obj"\
	"./DebugGNU/NiPreamble.obj"\
	"./DebugGNU/NiProject.obj"\
	"./DebugGNU/NiSkin.obj"\
	"./DebugGNU/NiSphereMap.obj"\
	"./DebugGNU/NiSwap.obj"\
	"./DebugGNU/NiTexTrans.obj"\
	"./DebugGNU/NiUncompress.obj"\
	"./DebugGNU/NiVifInit.obj"\
	"./DebugGNU/NiPackStrips.obj"\

COMPILE: $(OBJS)

"./DebugGNU/NiPS2BltSourceData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2BltSourceData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2BltSourceData.cpp" -o $@

"./DebugGNU/NiPS2Blur.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Blur.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Blur.cpp" -o $@

"./DebugGNU/NiPS2CodeStitch.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2CodeStitch.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2CodeStitch.cpp" -o $@

"./DebugGNU/NiPS2Control.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Control.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Control.cpp" -o $@

"./DebugGNU/NiPS2Dma.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Dma.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Dma.cpp" -o $@

"./DebugGNU/NiPS2DmaPacket.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2DmaPacket.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2DmaPacket.cpp" -o $@

"./DebugGNU/NiPS2FreePriQueue.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2FreePriQueue.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2FreePriQueue.cpp" -o $@

"./DebugGNU/NiPS2GeometryStreamer.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2GeometryStreamer.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2GeometryStreamer.cpp" -o $@

"./DebugGNU/NiPS2GifDma.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2GifDma.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2GifDma.cpp" -o $@

"./DebugGNU/NiPS2PackedVertexParams.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PackedVertexParams.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PackedVertexParams.cpp" -o $@

"./DebugGNU/NiPS2PackStrips.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PackStrips.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PackStrips.cpp" -o $@

"./DebugGNU/NiPS2PaletteData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PaletteData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PaletteData.cpp" -o $@

"./DebugGNU/NiPS2PaletteData4Bit.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PaletteData4Bit.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PaletteData4Bit.cpp" -o $@

"./DebugGNU/NiPS2PaletteData8Bit.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PaletteData8Bit.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PaletteData8Bit.cpp" -o $@

"./DebugGNU/NiPS2PrePackedBuffers.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PrePackedBuffers.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PrePackedBuffers.cpp" -o $@

"./DebugGNU/NiPS2PrePackedPass.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PrePackedPass.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2PrePackedPass.cpp" -o $@

"./DebugGNU/NiPS2RenderData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2RenderData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2RenderData.cpp" -o $@

"./DebugGNU/NiPS2RenderedTextureData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2RenderedTextureData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2RenderedTextureData.cpp" -o $@

"./DebugGNU/NiPS2Renderer.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Renderer.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2Renderer.cpp" -o $@

"./DebugGNU/NiPS2RendererSDM.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2RendererSDM.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2RendererSDM.cpp" -o $@

"./DebugGNU/NiPS2ScreenPoly.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2ScreenPoly.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2ScreenPoly.cpp" -o $@

"./DebugGNU/NiPS2ScreenShot.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2ScreenShot.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2ScreenShot.cpp" -o $@

"./DebugGNU/NiPS2SourceTextureData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2SourceTextureData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2SourceTextureData.cpp" -o $@

"./DebugGNU/NiPS2TextureData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2TextureData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2TextureData.cpp" -o $@

"./DebugGNU/NiPS2ThreePassTextureData.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2ThreePassTextureData.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2ThreePassTextureData.cpp" -o $@

"./DebugGNU/NiPS2UsedVramMap.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2UsedVramMap.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2UsedVramMap.cpp" -o $@

"./DebugGNU/NiPS2VertexFormat.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VertexFormat.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VertexFormat.cpp" -o $@

"./DebugGNU/NiPS2VifDma.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VifDma.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VifDma.cpp" -o $@

"./DebugGNU/NiPS2VramBltTxfr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramBltTxfr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramBltTxfr.cpp" -o $@

"./DebugGNU/NiPS2VramManager.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramManager.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramManager.cpp" -o $@

"./DebugGNU/NiPS2VramSrcTxfr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramSrcTxfr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramSrcTxfr.cpp" -o $@

"./DebugGNU/NiPS2VramTxfr.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramTxfr.cpp"
	$(CXX) $(CXX_FLAGS) "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPS2VramTxfr.cpp" -o $@

"./DebugGNU/NiClip.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiClip.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiClip.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiClip.dsm" -o $@

"./DebugGNU/NiFog.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiFog.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiFog.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiFog.dsm" -o $@

"./DebugGNU/NiLights.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiLights.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiLights.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiLights.dsm" -o $@

"./DebugGNU/NiLines.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiLines.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiLines.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiLines.dsm" -o $@

"./DebugGNU/NiParticle.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiParticle.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiParticle.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiParticle.dsm" -o $@

"./DebugGNU/NiPreamble.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPreamble.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiPreamble.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPreamble.dsm" -o $@

"./DebugGNU/NiProject.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiProject.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiProject.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiProject.dsm" -o $@

"./DebugGNU/NiSkin.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiSkin.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiSkin.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiSkin.dsm" -o $@

"./DebugGNU/NiSphereMap.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiSphereMap.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiSphereMap.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiSphereMap.dsm" -o $@

"./DebugGNU/NiSwap.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiSwap.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiSwap.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiSwap.dsm" -o $@

"./DebugGNU/NiTexTrans.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiTexTrans.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiTexTrans.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiTexTrans.dsm" -o $@

"./DebugGNU/NiUncompress.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiUncompress.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiUncompress.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiUncompress.dsm" -o $@

"./DebugGNU/NiVifInit.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiVifInit.dsm"
	$(DVP) $(DVP_FLAGS) -Wd,-MD,"$(INTDIR)/NiVifInit.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiVifInit.dsm" -o $@

"./DebugGNU/NiPackStrips.obj":
	@echo ProDG Compiling "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPackStrips.s"
	$(AS) $(AS_FLAGS) -Wa,-MD,"$(INTDIR)/NiPackStrips.d" "c:/Program Files/NDL/Gamebryo 1.2 Source/CoreLibs/NiPS2Renderer/NiPackStrips.s" -o $@

LIB: "../../../sdk/PS2/Lib/DebugGNU/NiPS2Renderer.lib"

"../../../sdk/PS2/Lib/DebugGNU/NiPS2Renderer.lib" : $(OBJS)
	@echo ProDG Creating Library $@
	$(AR) -M <"$(INTDIR)/_lib.txt"

