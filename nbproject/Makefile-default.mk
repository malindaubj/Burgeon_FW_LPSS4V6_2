#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Include project Makefile
ifeq "${IGNORE_LOCAL}" "TRUE"
# do not include local makefile. User is passing all local related variables already
else
include Makefile
# Include makefile containing local settings
ifeq "$(wildcard nbproject/Makefile-local-default.mk)" "nbproject/Makefile-local-default.mk"
include nbproject/Makefile-local-default.mk
endif
endif

# Environment
MKDIR=gnumkdir -p
RM=rm -f 
MV=mv 
CP=cp 

# Macros
CND_CONF=default
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
IMAGE_TYPE=debug
OUTPUT_SUFFIX=elf
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
else
IMAGE_TYPE=production
OUTPUT_SUFFIX=hex
DEBUGGABLE_SUFFIX=elf
FINAL_IMAGE=dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}
endif

ifeq ($(COMPARE_BUILD), true)
COMPARISON_BUILD=-mafrlcsj
else
COMPARISON_BUILD=
endif

ifdef SUB_IMAGE_ADDRESS

else
SUB_IMAGE_ADDRESS_COMMAND=
endif

# Object Directory
OBJECTDIR=build/${CND_CONF}/${IMAGE_TYPE}

# Distribution Directory
DISTDIR=dist/${CND_CONF}/${IMAGE_TYPE}

# Source Files Quoted if spaced
SOURCEFILES_QUOTED_IF_SPACED=API/CG_control.c API/LPSS4ERROR.c API/SystemHandling.c API/Utility.c API/VIctrl.c API/DigitalIO.c API/SMS_interface.c API/User_interface.c Drivers/PIC32MK_adchs.c Drivers/plib_clk.c Drivers/plib_evic.c Drivers/plib_power.c LPSS4MAIN.c LPSS4Config/LPSS4HardwareProfile.c

# Object Files Quoted if spaced
OBJECTFILES_QUOTED_IF_SPACED=${OBJECTDIR}/API/CG_control.o ${OBJECTDIR}/API/LPSS4ERROR.o ${OBJECTDIR}/API/SystemHandling.o ${OBJECTDIR}/API/Utility.o ${OBJECTDIR}/API/VIctrl.o ${OBJECTDIR}/API/DigitalIO.o ${OBJECTDIR}/API/SMS_interface.o ${OBJECTDIR}/API/User_interface.o ${OBJECTDIR}/Drivers/PIC32MK_adchs.o ${OBJECTDIR}/Drivers/plib_clk.o ${OBJECTDIR}/Drivers/plib_evic.o ${OBJECTDIR}/Drivers/plib_power.o ${OBJECTDIR}/LPSS4MAIN.o ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o
POSSIBLE_DEPFILES=${OBJECTDIR}/API/CG_control.o.d ${OBJECTDIR}/API/LPSS4ERROR.o.d ${OBJECTDIR}/API/SystemHandling.o.d ${OBJECTDIR}/API/Utility.o.d ${OBJECTDIR}/API/VIctrl.o.d ${OBJECTDIR}/API/DigitalIO.o.d ${OBJECTDIR}/API/SMS_interface.o.d ${OBJECTDIR}/API/User_interface.o.d ${OBJECTDIR}/Drivers/PIC32MK_adchs.o.d ${OBJECTDIR}/Drivers/plib_clk.o.d ${OBJECTDIR}/Drivers/plib_evic.o.d ${OBJECTDIR}/Drivers/plib_power.o.d ${OBJECTDIR}/LPSS4MAIN.o.d ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o.d

# Object Files
OBJECTFILES=${OBJECTDIR}/API/CG_control.o ${OBJECTDIR}/API/LPSS4ERROR.o ${OBJECTDIR}/API/SystemHandling.o ${OBJECTDIR}/API/Utility.o ${OBJECTDIR}/API/VIctrl.o ${OBJECTDIR}/API/DigitalIO.o ${OBJECTDIR}/API/SMS_interface.o ${OBJECTDIR}/API/User_interface.o ${OBJECTDIR}/Drivers/PIC32MK_adchs.o ${OBJECTDIR}/Drivers/plib_clk.o ${OBJECTDIR}/Drivers/plib_evic.o ${OBJECTDIR}/Drivers/plib_power.o ${OBJECTDIR}/LPSS4MAIN.o ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o

# Source Files
SOURCEFILES=API/CG_control.c API/LPSS4ERROR.c API/SystemHandling.c API/Utility.c API/VIctrl.c API/DigitalIO.c API/SMS_interface.c API/User_interface.c Drivers/PIC32MK_adchs.c Drivers/plib_clk.c Drivers/plib_evic.c Drivers/plib_power.c LPSS4MAIN.c LPSS4Config/LPSS4HardwareProfile.c



CFLAGS=
ASFLAGS=
LDLIBSOPTIONS=

############# Tool locations ##########################################
# If you copy a project from one host to another, the path where the  #
# compiler is installed may be different.                             #
# If you open this project with MPLAB X in the new host, this         #
# makefile will be regenerated and the paths will be corrected.       #
#######################################################################
# fixDeps replaces a bunch of sed/cat/printf statements that slow down the build
FIXDEPS=fixDeps

.build-conf:  ${BUILD_SUBPROJECTS}
ifneq ($(INFORMATION_MESSAGE), )
	@echo $(INFORMATION_MESSAGE)
endif
	${MAKE}  -f nbproject/Makefile-default.mk dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}

MP_PROCESSOR_OPTION=32MK1024GPK100
MP_LINKER_FILE_OPTION=
# ------------------------------------------------------------------------------------
# Rules for buildStep: assemble
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: assembleWithPreprocess
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compile
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
${OBJECTDIR}/API/CG_control.o: API/CG_control.c  .generated_files/736aaf44cfe7475ef3d53178559195e3dd661ed0.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/CG_control.o.d 
	@${RM} ${OBJECTDIR}/API/CG_control.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/CG_control.o.d" -o ${OBJECTDIR}/API/CG_control.o API/CG_control.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/LPSS4ERROR.o: API/LPSS4ERROR.c  .generated_files/dc62fd41e9e6776eb29c28c3cbfbdeaea4dd290a.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/LPSS4ERROR.o.d 
	@${RM} ${OBJECTDIR}/API/LPSS4ERROR.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/LPSS4ERROR.o.d" -o ${OBJECTDIR}/API/LPSS4ERROR.o API/LPSS4ERROR.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/SystemHandling.o: API/SystemHandling.c  .generated_files/9226a0f12328776420cb6b38414b5d1213b549bc.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/SystemHandling.o.d 
	@${RM} ${OBJECTDIR}/API/SystemHandling.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/SystemHandling.o.d" -o ${OBJECTDIR}/API/SystemHandling.o API/SystemHandling.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/Utility.o: API/Utility.c  .generated_files/680043974f70c2ba8738ded1e33103b023a05205.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/Utility.o.d 
	@${RM} ${OBJECTDIR}/API/Utility.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/Utility.o.d" -o ${OBJECTDIR}/API/Utility.o API/Utility.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/VIctrl.o: API/VIctrl.c  .generated_files/6e30d7202f948ef8676cddfc1b99c438ff88fa7.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/VIctrl.o.d 
	@${RM} ${OBJECTDIR}/API/VIctrl.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/VIctrl.o.d" -o ${OBJECTDIR}/API/VIctrl.o API/VIctrl.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/DigitalIO.o: API/DigitalIO.c  .generated_files/a2b8065d16745774215c57e0a1387ed891577284.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/DigitalIO.o.d 
	@${RM} ${OBJECTDIR}/API/DigitalIO.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/DigitalIO.o.d" -o ${OBJECTDIR}/API/DigitalIO.o API/DigitalIO.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/SMS_interface.o: API/SMS_interface.c  .generated_files/68762a450a59982ba3bed1594cc243b642bc8ec1.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/SMS_interface.o.d 
	@${RM} ${OBJECTDIR}/API/SMS_interface.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/SMS_interface.o.d" -o ${OBJECTDIR}/API/SMS_interface.o API/SMS_interface.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/User_interface.o: API/User_interface.c  .generated_files/3812bf4b6f3aea0b95d7a8ab658d7ab89d022328.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/User_interface.o.d 
	@${RM} ${OBJECTDIR}/API/User_interface.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/User_interface.o.d" -o ${OBJECTDIR}/API/User_interface.o API/User_interface.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/PIC32MK_adchs.o: Drivers/PIC32MK_adchs.c  .generated_files/5148145ef8bfdc5f56a0d3e9f91bc9676744af3.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/PIC32MK_adchs.o.d 
	@${RM} ${OBJECTDIR}/Drivers/PIC32MK_adchs.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/PIC32MK_adchs.o.d" -o ${OBJECTDIR}/Drivers/PIC32MK_adchs.o Drivers/PIC32MK_adchs.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/plib_clk.o: Drivers/plib_clk.c  .generated_files/df9ec0ee6464cc01e1d33dae371a29355b5455d5.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/plib_clk.o.d 
	@${RM} ${OBJECTDIR}/Drivers/plib_clk.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/plib_clk.o.d" -o ${OBJECTDIR}/Drivers/plib_clk.o Drivers/plib_clk.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/plib_evic.o: Drivers/plib_evic.c  .generated_files/41702d99946ab86dec2151e7d6d50c2ec6b3462f.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/plib_evic.o.d 
	@${RM} ${OBJECTDIR}/Drivers/plib_evic.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/plib_evic.o.d" -o ${OBJECTDIR}/Drivers/plib_evic.o Drivers/plib_evic.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/plib_power.o: Drivers/plib_power.c  .generated_files/57233cb99e939f19555ea7b4b1769c2a94386042.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/plib_power.o.d 
	@${RM} ${OBJECTDIR}/Drivers/plib_power.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/plib_power.o.d" -o ${OBJECTDIR}/Drivers/plib_power.o Drivers/plib_power.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/LPSS4MAIN.o: LPSS4MAIN.c  .generated_files/ca29c3112dab6c07b87cec889268367ce37b7018.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/LPSS4MAIN.o.d 
	@${RM} ${OBJECTDIR}/LPSS4MAIN.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/LPSS4MAIN.o.d" -o ${OBJECTDIR}/LPSS4MAIN.o LPSS4MAIN.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o: LPSS4Config/LPSS4HardwareProfile.c  .generated_files/37eb1543fa16889929ca6ac6e35cf25effbb33d5.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/LPSS4Config" 
	@${RM} ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o.d 
	@${RM} ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE) -g -D__DEBUG -D__MPLAB_DEBUGGER_ICD3=1  -fframe-base-loclist  -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o.d" -o ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o LPSS4Config/LPSS4HardwareProfile.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
else
${OBJECTDIR}/API/CG_control.o: API/CG_control.c  .generated_files/c3bfd56459cdafffd553f56e4373d4c8dc87d143.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/CG_control.o.d 
	@${RM} ${OBJECTDIR}/API/CG_control.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/CG_control.o.d" -o ${OBJECTDIR}/API/CG_control.o API/CG_control.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/LPSS4ERROR.o: API/LPSS4ERROR.c  .generated_files/f9accef8034df1d7958f7183b1410d3196f7141d.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/LPSS4ERROR.o.d 
	@${RM} ${OBJECTDIR}/API/LPSS4ERROR.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/LPSS4ERROR.o.d" -o ${OBJECTDIR}/API/LPSS4ERROR.o API/LPSS4ERROR.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/SystemHandling.o: API/SystemHandling.c  .generated_files/38b66282c86da45b24ddb88e637cbc781d1a745d.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/SystemHandling.o.d 
	@${RM} ${OBJECTDIR}/API/SystemHandling.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/SystemHandling.o.d" -o ${OBJECTDIR}/API/SystemHandling.o API/SystemHandling.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/Utility.o: API/Utility.c  .generated_files/290c1b808a37f366bb1413633ed5fbcd33e3abb3.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/Utility.o.d 
	@${RM} ${OBJECTDIR}/API/Utility.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/Utility.o.d" -o ${OBJECTDIR}/API/Utility.o API/Utility.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/VIctrl.o: API/VIctrl.c  .generated_files/81cba68552df3eab85d90479c2560ec858c1d1b4.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/VIctrl.o.d 
	@${RM} ${OBJECTDIR}/API/VIctrl.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/VIctrl.o.d" -o ${OBJECTDIR}/API/VIctrl.o API/VIctrl.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/DigitalIO.o: API/DigitalIO.c  .generated_files/de9cdfc10064908ada8c568b7b89d3766a1c968.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/DigitalIO.o.d 
	@${RM} ${OBJECTDIR}/API/DigitalIO.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/DigitalIO.o.d" -o ${OBJECTDIR}/API/DigitalIO.o API/DigitalIO.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/SMS_interface.o: API/SMS_interface.c  .generated_files/ae39829ae7bc7e534e957161fadef529a4cc1d08.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/SMS_interface.o.d 
	@${RM} ${OBJECTDIR}/API/SMS_interface.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/SMS_interface.o.d" -o ${OBJECTDIR}/API/SMS_interface.o API/SMS_interface.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/API/User_interface.o: API/User_interface.c  .generated_files/ca7086e88710d2cfa1372a63717168d8e3184461.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/API" 
	@${RM} ${OBJECTDIR}/API/User_interface.o.d 
	@${RM} ${OBJECTDIR}/API/User_interface.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/API/User_interface.o.d" -o ${OBJECTDIR}/API/User_interface.o API/User_interface.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/PIC32MK_adchs.o: Drivers/PIC32MK_adchs.c  .generated_files/bff03f6dbcc1c084c527a6b0a596b318e987eb3a.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/PIC32MK_adchs.o.d 
	@${RM} ${OBJECTDIR}/Drivers/PIC32MK_adchs.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/PIC32MK_adchs.o.d" -o ${OBJECTDIR}/Drivers/PIC32MK_adchs.o Drivers/PIC32MK_adchs.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/plib_clk.o: Drivers/plib_clk.c  .generated_files/9abef6a3bf3581cef4417277fb48b379aa5dd219.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/plib_clk.o.d 
	@${RM} ${OBJECTDIR}/Drivers/plib_clk.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/plib_clk.o.d" -o ${OBJECTDIR}/Drivers/plib_clk.o Drivers/plib_clk.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/plib_evic.o: Drivers/plib_evic.c  .generated_files/6e39e14ab3217c52d74653c2ed1b310f97b2f2dd.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/plib_evic.o.d 
	@${RM} ${OBJECTDIR}/Drivers/plib_evic.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/plib_evic.o.d" -o ${OBJECTDIR}/Drivers/plib_evic.o Drivers/plib_evic.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/Drivers/plib_power.o: Drivers/plib_power.c  .generated_files/85b5ba388eafc775244f5520d5a7a52a0fc8ee8.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/Drivers" 
	@${RM} ${OBJECTDIR}/Drivers/plib_power.o.d 
	@${RM} ${OBJECTDIR}/Drivers/plib_power.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/Drivers/plib_power.o.d" -o ${OBJECTDIR}/Drivers/plib_power.o Drivers/plib_power.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/LPSS4MAIN.o: LPSS4MAIN.c  .generated_files/42b0908f983056807c453a9dd49bc2a2996c19ee.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}" 
	@${RM} ${OBJECTDIR}/LPSS4MAIN.o.d 
	@${RM} ${OBJECTDIR}/LPSS4MAIN.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/LPSS4MAIN.o.d" -o ${OBJECTDIR}/LPSS4MAIN.o LPSS4MAIN.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o: LPSS4Config/LPSS4HardwareProfile.c  .generated_files/e5fe2e97649dcfba1c8caa99d317021f9d65eb6f.flag .generated_files/69ae36bd3e5afac5228338af48b48e5976788a46.flag
	@${MKDIR} "${OBJECTDIR}/LPSS4Config" 
	@${RM} ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o.d 
	@${RM} ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o 
	${MP_CC}  $(MP_EXTRA_CC_PRE)  -g -x c -c -mprocessor=$(MP_PROCESSOR_OPTION)  -MP -MMD -MF "${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o.d" -o ${OBJECTDIR}/LPSS4Config/LPSS4HardwareProfile.o LPSS4Config/LPSS4HardwareProfile.c    -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -mdfp="${DFP_DIR}"  
	
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: compileCPP
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
else
endif

# ------------------------------------------------------------------------------------
# Rules for buildStep: link
ifeq ($(TYPE_IMAGE), DEBUG_RUN)
dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk    
	@${MKDIR} dist/${CND_CONF}/${IMAGE_TYPE} 
	${MP_CC} $(MP_EXTRA_LD_PRE) -g -mdebugger -D__MPLAB_DEBUGGER_ICD3=1 -mprocessor=$(MP_PROCESSOR_OPTION)  -o dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)   -mreserve=data@0x0:0x36F   -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--defsym=__MPLAB_DEBUG=1,--defsym=__DEBUG=1,-D=__DEBUG_D,--defsym=__MPLAB_DEBUGGER_ICD3=1,--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,dist/${CND_CONF}/${IMAGE_TYPE}/memoryfile.xml -mdfp="${DFP_DIR}"
	
else
dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${OUTPUT_SUFFIX}: ${OBJECTFILES}  nbproject/Makefile-${CND_CONF}.mk   
	@${MKDIR} dist/${CND_CONF}/${IMAGE_TYPE} 
	${MP_CC} $(MP_EXTRA_LD_PRE)  -mprocessor=$(MP_PROCESSOR_OPTION)  -o dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} ${OBJECTFILES_QUOTED_IF_SPACED}          -DXPRJ_default=$(CND_CONF)  -legacy-libc  $(COMPARISON_BUILD)  -Wl,--defsym=__MPLAB_BUILD=1$(MP_EXTRA_LD_POST)$(MP_LINKER_FILE_OPTION),--no-code-in-dinit,--no-dinit-in-serial-mem,-Map="${DISTDIR}/${PROJECTNAME}.${IMAGE_TYPE}.map",--memorysummary,dist/${CND_CONF}/${IMAGE_TYPE}/memoryfile.xml -mdfp="${DFP_DIR}"
	${MP_CC_DIR}\\xc32-bin2hex dist/${CND_CONF}/${IMAGE_TYPE}/LPSS4V6_2.X.${IMAGE_TYPE}.${DEBUGGABLE_SUFFIX} 
endif


# Subprojects
.build-subprojects:


# Subprojects
.clean-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r build/default
	${RM} -r dist/default

# Enable dependency checking
.dep.inc: .depcheck-impl

DEPFILES=$(shell mplabwildcard ${POSSIBLE_DEPFILES})
ifneq (${DEPFILES},)
include ${DEPFILES}
endif
