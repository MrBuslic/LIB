project("fm_o1_dll")


file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

add_definitions(-DUNICODE -D_SCL_SECURE_NO_WARNINGS -D_CONSOLE -DPAR_FPO_INTERNAL -DRAB_ZONE_FCO
 			-D_RASTR -D_PKOOI_O1 -D_IMIT_SBOI_F_IK15 -D_ZLIB_ -D_COMP4_ -D_LOC_joinFon -D_FM_PKOOI_ 
 			-D_PKOOI_CIK -DRAND_MOD_FON -D_FM_O1)
add_definitions(-fpermissive)			
cmake_minimum_required(VERSION 2.8)

SET(HEADERS fpo/SD.h 
			fpo/structs.h
			functions_dll.h )
SET(SOURCES ifunc/comp4/comp4.c
			tpo/fils.c 
			tpo/fpm.c 
			fpo/fpo_par.c 
			fpo/par_jv.c 
			fpo/par_target_spk.c  
			fpo/par_target_upk.c
			fpo/Pe4ati.c
			fpo/Proc_for_OP.c
			fpo/Proc_for_TO.c
			fpo/Proc_fvi.c
			fpo/Proc_peres4et.c
			fpo/set_nastr_par.c
			fpo/set_nastr_par_so.c
			ifunc/rt_serv.c
			pk_ooi_o1/proc_for_szh_vosst.c
			pk_ooi_o1/PKOI_O1.c
			pk_ooi_o1/Proc_oc_k_kadra.c
			pk_ooi_o1/Proc_vosst.c
			pk_ooi_o1/Proc_vosst_ZBK.c
			pk_ooi_o1/Vosst_inf_mas.c
			spo_soi/Proc_form_IK15.c
			spo_soi/Proc_form_IK8.c
			spo_soi/Proc_szhat.c
			tpo/wrfile.c
			upr_fpo/Proc_sli_nv.c
			uvp/uvp.c
			functions_dll.cpp
			main.cpp)
if(WIN32)
	add_definitions(-DWIN32)
else()
	add_definitions(-DLINUX)
endif()
			
add_library(fm_o1_dll SHARED ${HEADERS} ${SOURCES} functions_dll.rc)
if(WIN32)

SET_TARGET_PROPERTIES(fm_o1_dll PROPERTIES LINK_FLAGS  "/NODEFAULTLIB:\"LIBC\" /SAFESEH:\"NO\"")
endif()

