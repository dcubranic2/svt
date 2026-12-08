# Microsoft Developer Studio Project File - Name="spire" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=spire - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "spire.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "spire.mak" CFG="spire - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "spire - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "spire - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "spire - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /G6 /MT /W3 /GX /Z7 /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib opengl32.lib glu32.lib winmm.lib /nologo /subsystem:windows /debug /machine:I386

!ELSEIF  "$(CFG)" == "spire - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /YX /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /WX /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /FD /GZ /c
# SUBTRACT CPP /Fr /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib opengl32.lib glu32.lib winmm.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept

!ENDIF 

# Begin Target

# Name "spire - Win32 Release"
# Name "spire - Win32 Debug"
# Begin Group "glsl shaders"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\glsl\frag_unlit.txt
# End Source File
# Begin Source File

SOURCE=.\glsl\fragshad.txt
# End Source File
# Begin Source File

SOURCE=.\glsl\mip_shader.txt
# End Source File
# Begin Source File

SOURCE=.\glsl\miplevel_func.txt
# End Source File
# Begin Source File

SOURCE=.\glsl\virt_tex.txt
# End Source File
# End Group
# Begin Group "arb_fragment_program"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\frag_prog\fragprog.txt
# End Source File
# Begin Source File

SOURCE=.\frag_prog\fragprog_opt.txt
# End Source File
# Begin Source File

SOURCE=.\frag_prog\fragprog_unlit.txt
# End Source File
# Begin Source File

SOURCE=.\frag_prog\mip_prog.txt
# End Source File
# Begin Source File

SOURCE=.\frag_prog\mip_prog_opt.txt
# End Source File
# End Group
# Begin Group "fonts"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\fonts\consolas_10.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_12.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_16.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_20.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_24.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_30.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_36.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_40.c
# End Source File
# Begin Source File

SOURCE=.\fonts\consolas_48.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_16.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_20.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_30.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_36.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_40.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_44.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_50.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_56.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_60.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_64.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_68.c
# End Source File
# Begin Source File

SOURCE=.\fonts\times_72.c
# End Source File
# End Group
# Begin Group "iprof"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\prof.h
# End Source File
# Begin Source File

SOURCE=.\prof_draw.c
# End Source File
# Begin Source File

SOURCE=.\prof_gather.c
# End Source File
# Begin Source File

SOURCE=.\prof_gather.h
# End Source File
# Begin Source File

SOURCE=.\prof_internal.h
# End Source File
# Begin Source File

SOURCE=.\prof_process.c
# End Source File
# Begin Source File

SOURCE=.\prof_win32.c
# End Source File
# Begin Source File

SOURCE=.\prof_win32.h
# End Source File
# End Group
# Begin Group "gl helpers"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\glall.h
# End Source File
# Begin Source File

SOURCE=.\glext.h
# End Source File
# Begin Source File

SOURCE=.\glext_list.txt

!IF  "$(CFG)" == "spire - Win32 Release"

# Begin Custom Build
InputPath=.\glext_list.txt

BuildCmds= \
	glextgen $(InputPath)

"glextdef.c" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)

"glextdef.h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)
# End Custom Build

!ELSEIF  "$(CFG)" == "spire - Win32 Debug"

# Begin Custom Build
InputPath=.\glext_list.txt

BuildCmds= \
	glextgen $(InputPath)

"glextdef.c" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)

"glextdef.h" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
   $(BuildCmds)
# End Custom Build

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\glextdef.c
# End Source File
# Begin Source File

SOURCE=.\glextdef.h
# End Source File
# End Group
# Begin Group "stb libs"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\stb.c
# End Source File
# Begin Source File

SOURCE=.\stb.h
# End Source File
# Begin Source File

SOURCE=.\stb_gl.h
# End Source File
# Begin Source File

SOURCE=.\stb_image.c
# End Source File
# Begin Source File

SOURCE=.\stb_image.h
# End Source File
# Begin Source File

SOURCE=.\stb_wingraph.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\all.h
# End Source File
# Begin Source File

SOURCE=.\demo.c
# End Source File
# Begin Source File

SOURCE=.\demo.h
# End Source File
# Begin Source File

SOURCE=.\diagram.c
# End Source File
# Begin Source File

SOURCE=.\map.c
# End Source File
# Begin Source File

SOURCE=.\pgen_bitmap.c
# End Source File
# Begin Source File

SOURCE=.\pgen_bitmap.h
# End Source File
# Begin Source File

SOURCE=.\svt_phystex.c
# End Source File
# Begin Source File

SOURCE=.\svt_phystex.h
# End Source File
# Begin Source File

SOURCE=.\svt_sparsetex.c
# End Source File
# Begin Source File

SOURCE=.\svt_sparsetex.h
# End Source File
# Begin Source File

SOURCE=.\svt_vtex.c
# End Source File
# Begin Source File

SOURCE=.\svt_vtex.h
# End Source File
# Begin Source File

SOURCE=.\text.c
# End Source File
# Begin Source File

SOURCE=.\vec3f.c
# End Source File
# Begin Source File

SOURCE=.\vec3f.h
# End Source File
# End Target
# End Project
