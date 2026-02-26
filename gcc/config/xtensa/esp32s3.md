(include "xtensa.md")
;;=========================================================================
;; Register constraints.
;;=========================================================================
(define_register_constraint "v" "TARGET_ESP32S3 ? QR_REGS : NO_REGS"
	"Extra 128-bit registers @code{q0}-@code{q7}; only available if
	the target cpu is the ESP32-S3 SOC.")

(define_constraint "z"
	"A 128-bit constant zero vector or scalar zero."
	(and (match_code "const_vector,const_double,const_int")
		(match_test "op == CONST0_RTX (mode)")))

(define_memory_constraint "y"
  "A 128-bit aligned memory operand for SIMD bus access."
  (and (match_code "mem")
      (match_test "aligned_16_address (XEXP (op, 0), SImode)")))

;;=========================================================================
;; Predicates.
;;=========================================================================
(define_predicate "sel2_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_sel (INTVAL (op), 1)")))

(define_predicate "sel4_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_sel (INTVAL (op), 3)")))

(define_predicate "sel8_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_sel (INTVAL (op), 7)")))

(define_predicate "sel16_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_sel (INTVAL (op), 15)")))

(define_predicate "imm_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_imm (INTVAL (op))")))

(define_predicate "imm2_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_imm2 (INTVAL (op))")))

(define_predicate "imm4_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_imm4 (INTVAL (op))")))

(define_predicate "imm8_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_imm8 (INTVAL (op))")))

(define_predicate "imm16_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_imm16 (INTVAL (op))")))

(define_predicate "imm16f_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_imm16f (INTVAL (op))")))

(define_predicate "imm256_operand"
	(and (match_code "const_int")
		(match_test "esp32s3_imm256 (INTVAL (op))")))

(define_predicate "aligned_4_address"
	(match_code "and,post_modify") {
	rtx base = op;
	if (GET_CODE(op) == POST_MODIFY) base = XEXP(op, 0);
	if (GET_CODE(base) == AND) {
		rtx op1 = XEXP(base, 1);
		return (CONST_INT_P(op1) && INTVAL(op1) == -4);
	}
	return register_operand(base, SImode);
})

(define_predicate "aligned_16_address"
	(match_code "and,post_modify") {
	rtx base = op;
	if (GET_CODE(op) == POST_MODIFY) base = XEXP(op, 0);
	if (GET_CODE(base) == AND) {
		rtx op1 = XEXP(base, 1);
		return (CONST_INT_P(op1) && INTVAL(op1) == -16);
	}
	return register_operand(base, SImode);
})

;;=========================================================================
;; Mode and Type Attributes.
;;=========================================================================
;; All 128-bit modes for movement and bitwise logic
(define_mode_iterator V128 [V4SI V8HI V16QI V4SF])

;; Only integer 4x32-bit integer and float
(define_mode_iterator V32 [V4SI V4SF])

;; Only integer 128-bit modes for specific integer math
(define_mode_iterator VINT [V4SI V8HI V16QI])

(define_mode_attr inner [
		(V16QI "QI") (V8HI "HI") (V4SI "SI") (V4SF "SF")
    (V2SI "SI") (V2SF "SF")
])

(define_mode_attr base [
    (V16QI "qi") (V8HI "hi") (V4SI "si") (V4SF "sf")
    (V2SI "si") (V2SF "sf")
])

;; Mode size attribute string
(define_mode_attr v_sz [
    (V16QI "8") (V8HI "16") (V4SI "32") (V4SF "32")
    (V2SI "32") (V2SF "32")
    (TI "128")
])

;; User-defined register constants
(define_constants [
	(ACCX_0     44) (ACCX_1   45)
	(QACC_H_0   46)	(QACC_H_1 47)	(QACC_H_2 48)	(QACC_H_3 49)	(QACC_H_4 50)
	(QACC_L_0   51)	(QACC_L_1 52)	(QACC_L_2 53)	(QACC_L_3 54)	(QACC_L_4 55)
	(SAR        56)
	(SAR_BYTE   57)
	(FFT_BW     58)
	(UA_STATE_0 59)	(UA_STATE_1 60)	(UA_STATE_2 61)	(UA_STATE_3 62)
	(GPIO_OUT   63)
])

;; Iterators for segment suffixes
(define_int_iterator ACCX_SEG  [0 1])
(define_int_iterator QACC_SEG  [0 1 2 3 4])
(define_int_iterator UA_SEG    [0 1 2 3])

;; Mappings to the User-defined Register Constants
(define_int_attr accx_reg [(0 "ACCX_0") (1 "ACCX_1")])

(define_int_attr qacc_h_reg [
	(0 "QACC_H_0") (1 "QACC_H_1") (2 "QACC_H_2") (3 "QACC_H_3") (4 "QACC_H_4")
])

(define_int_attr qaccl_reg [
	(0 "QACC_L_0") (1 "QACC_L_1") (2 "QACC_L_2") (3 "QACC_L_3") (4 "QACC_L_4")
])

;; Attribute for defining incrementing effects
(define_attr "pipe_op" "NONE,IMM,IP,XP,BC" (const_string "NONE"))

(define_c_enum "unspec" [
    UNSPEC_EE_BITREV
    UNSPEC_EE_CMUL
    UNSPEC_EE_MOVI_Q
    UNSPEC_EE_VMUL
    UNSPEC_EE_VZIP
    UNSPEC_EE_VUNZIP
])

(define_c_enum "unspecv" [
    UNSPECV_RSR
    UNSPECV_WSR
		UNSPECV_XSR
    UNSPECV_RUR
		UNSPECV_WUR
		UNSPECV_ZERO_Q
		UNSPECV_ZERO_ACCX
		UNSPECV_ZERO_QACC
])

;;=========================================================================
;; Instruction Reservations.
;;=========================================================================
;; SIMD Loads (Fused or standard)
;; We give these a latency of 2, matching the standard memory load.
(define_insn_reservation "xtensa_simd_load" 2
    (and (not (match_test "TARGET_PSRAM_FIX"))
    (eq_attr "type" "simd_load"))
    "nothing")

;; SIMD Stores
(define_insn_reservation "xtensa_simd_store" 1
    (and (not (match_test "TARGET_PSRAM_FIX"))
    (eq_attr "type" "simd_store"))
    "nothing")

;; Handle PSRAM fix for SIMD if necessary
(define_insn_reservation "xtensa_simd_load_psram_fix" 2
    (and (match_test "TARGET_PSRAM_FIX")
    (eq_attr "type" "simd_load"))
    "loadstore*5")

;;=========================================================================
;; Processor Control Instructions.
;;=========================================================================
;; 1. Read Special Register SAR
;;(define_insn "rsr_sar"
;;  [(set (match_operand:SI 0 "register_operand" "=r")
;;    (reg:SI SAR))]
;;  "TARGET_EE_SIMD"
;;  "RSR.SAR\t%0"
;;  [(set_attr "type" "move")
;;  (set_attr "mode" "SI")
;;  (set_attr "length" "3")])

;; 2. Write Special Register SAR
;;(define_insn "wsr_sar"
;;  [(set (reg:SI SAR)
;;    (match_operand:SI 0 "register_operand" "r"))]
;;  "TARGET_EE_SIMD"
;;  "WSR.SAR\t%0"
;;  [(set_attr "type" "move")
;;  (set_attr "mode" "SI")
;;  (set_attr "length" "3")])

;; 3. Exchange Special Register SAR
;;(define_insn "xsr_sar"
;;  [(parallel [
;;    (set (match_operand:SI 0 "register_operand" "=r")
;;      (reg:SI SAR))
;;    (set (reg:SI SAR)
;;      (match_operand:SI 1 "register_operand" "0"))])]
;;  "TARGET_EE_SIMD"
;;  "XSR.SAR\t%0"
;;  [(set_attr "type" "move")
;;  (set_attr "mode" "SI")
;;  (set_attr "length" "3")])

;;=========================================================================
;; Zero Register Instructions.
;;=========================================================================
;; (EE.ZERO.Q qa) : Clear register qa to 0
(define_insn "ee_zero_q"
	[(set (match_operand:TI 0 "register_operand" "=v")
		(unspec_volatile:TI [(const_int 0)] UNSPECV_ZERO_Q))]
	"TARGET_CP3"
	"EE.ZERO.Q\t%0"
	[(set_attr "type" "move")
	(set_attr "length" "3")])

;; (EE.ZERO.Q qa) : Clear value in 40-bit ACCX register to 0
(define_insn "ee_zero_accx"
  [(parallel [
		(set (reg:SI ACCX_0) (const_int 0))
		(set (reg:SI ACCX_1) (const_int 0))
		(unspec_volatile:SI [(const_int 0)] UNSPECV_ZERO_ACCX)])]
  "TARGET_CP3"
  "EE.ZERO.ACCX"
  [(set_attr "type" "move")
	(set_attr "length" "3")])

;; (EE.ZERO.Q qa) : Clear the value in QACCH/L registers to 0
(define_insn "ee_zero_qacc"
  [(parallel [
		;; 1. Clear High bank
		(set (reg:SI QACC_H_0) (const_int 0))
		(set (reg:SI QACC_H_1) (const_int 0))
		(set (reg:SI QACC_H_2) (const_int 0))
		(set (reg:SI QACC_H_3) (const_int 0))
		(set (reg:SI QACC_H_4) (const_int 0))
		;; 2. Clear Low bank
		(set (reg:SI QACC_L_0) (const_int 0))
		(set (reg:SI QACC_L_1) (const_int 0))
		(set (reg:SI QACC_L_2) (const_int 0))
		(set (reg:SI QACC_L_3) (const_int 0))
		(set (reg:SI QACC_L_4) (const_int 0))
		(unspec_volatile:SI [(const_int 0)] UNSPECV_ZERO_QACC)])]
  "TARGET_CP3"
  "EE.ZERO.QACC"
  [(set_attr "type" "move")
	(set_attr "length" "3")])

;;=========================================================================
;; Base Patterns.
;;=========================================================================
(define_expand "mov<mode>"
	[(set (match_operand:VINT 0 "nonimmed_operand" "")
				(match_operand:VINT 1 "general_operand" ""))]
	"TARGET_EE_SIMD" {
	if (CONSTANT_P(operands[1]) && operands[1] != CONST0_RTX(<MODE>mode))
		operands[1] = force_const_mem(<MODE>mode, operands[1]);

	if (!register_operand(operands[0], <MODE>mode)
			&& !register_operand(operands[1], <MODE>mode))
		operands[1] = force_reg(<MODE>mode, operands[1]);
})

(define_insn "mov<mode>_internal"
	[(set (match_operand:VINT 0 "nonimmed_operand" "=v,v,m,v")
        (match_operand:VINT 1 "move_operand"      "v,m,v,z"))]
	"TARGET_EE_SIMD"
	"@
	EE.MV.QR\t%0, %1            ;; QR -> QR
	#                           ;; Mem -> QR (Split to EE.VLD.128.IP)
	#                           ;; QR -> Mem (Split to EE.VST.128.IP)
	EE.ZERO.Q\t%0               ;; Constant Zero"
	[(set_attr "type" "move,load,store,move")
	(set_attr "mode" "<MODE>")
	(set_attr "length" "3,3,3,3")])

(define_expand "movv4sf"
	[(set (match_operand:V4SF 0 "nonimmed_operand" "")
				(match_operand:V4SF 1 "general_operand" ""))]
	"TARGET_CP3" {
	/* 1. Force constants into the literal pool if we can't load them directly */
	if (CONSTANT_P (operands[1]))
			operands[1] = force_const_mem(V4SFmode, operands[1]);

	/* 2. No Memory-to-Memory moves; force one into a register */
	if (!register_operand(operands[0], V4SFmode)
			&& !register_operand(operands[1], V4SFmode))
			operands[1] = force_reg(V4SFmode, operands[1]);
})

(define_insn "movv4sf_internal"
	[(set (match_operand:V4SF 0 "nonimmed_operand" "=f,f,y")
				(match_operand:V4SF 1 "move_operand"    "f,y,f"))]
	"TARGET_EE_SIMD && (register_operand (operands[0], V4SFmode)
                  || register_operand (operands[1], V4SFmode))"
	"@
	#                           ;; FP  -> FP  (Split to 4x MOV.S)
	#                           ;; Mem -> FP  (Split to EE.LDF.128.IP)
	#                           ;; FP  -> Mem (Split to EE.STF.128.IP)"
	[(set_attr "type" "farith,fload,fstore")
	(set_attr "mode" "V4SF")
	(set_attr "length" "12,4,4")])

;; Split V4SF FP -> FP into 4 scalar moves
(define_split
  [(set (match_operand:V4SF 0 "register_operand")
        (match_operand:V4SF 1 "register_operand"))]
  "TARGET_EE_SIMD && reload_completed
			&& FP_REG_P(REGNO(operands[0]))
			&& FP_REG_P(REGNO(operands[1]))"
  [(const_int 0)]
{
  for (int i = 0; i < 4; i++) {
    emit_move_insn(gen_rtx_REG(SFmode, REGNO(operands[0]) + i),
									gen_rtx_REG(SFmode, REGNO(operands[1]) + i));
  }
  DONE;
})

(define_split
  [(set (match_operand:V4SF 0 "nonimmed_operand")
        (match_operand:V4SF 1 "general_operand"))]
  "TARGET_EE_SIMD && reload_completed && (MEM_P(operands[0]) || MEM_P(operands[1]))"
  [(const_int 0)]
{
  /* 1. Memory to FR Bank (Load) */
  if (REG_P(operands[0]) && FP_REG_P(REGNO(operands[0]))) {
    rtx addr = XEXP(operands[1], 0);
    /* Shatter the V4SF into 4 independent SF registers */
    rtx r0 = simplify_gen_subreg(SFmode, operands[0], V4SFmode, 0);
    rtx r1 = simplify_gen_subreg(SFmode, operands[0], V4SFmode, 4);
    rtx r2 = simplify_gen_subreg(SFmode, operands[0], V4SFmode, 8);
    rtx r3 = simplify_gen_subreg(SFmode, operands[0], V4SFmode, 12);

    /* Use 16-byte increment to match the 128-bit width */
    emit_insn(gen_ee_ldf_128_ip(r0, r1, r2, r3, addr, GEN_INT(16)));
    DONE;
  }

  /* 2. FR Bank to Memory (Store) */
  if (MEM_P(operands[0]) && REG_P(operands[1]) && FP_REG_P(REGNO(operands[1]))) {
    rtx addr = XEXP(operands[0], 0);
    /* Shatter the source V4SF into 4 independent SF registers */
    rtx r0 = simplify_gen_subreg(SFmode, operands[1], V4SFmode, 0);
    rtx r1 = simplify_gen_subreg(SFmode, operands[1], V4SFmode, 4);
    rtx r2 = simplify_gen_subreg(SFmode, operands[1], V4SFmode, 8);
    rtx r3 = simplify_gen_subreg(SFmode, operands[1], V4SFmode, 12);

    emit_insn(gen_ee_stf_128_ip(r0, r1, r2, r3, addr, GEN_INT(16)));
    DONE;
  }
})

(define_expand "vec_extract<mode><base>"
  [(set (match_operand:<inner> 0 "register_operand")
        (vec_select:<inner>
          (match_operand:V32 1 "register_operand")
          (parallel [(match_operand:SI 2 "const_int_operand")])))]
  "TARGET_CP3" {
  emit_insn(gen_ee_movi_32_a_<mode>(operands[0], operands[1], operands[2]));
  DONE;
})

;; Standard name for the vector set optab
(define_expand "vec_set<mode>"
  [(set (match_operand:V32 0 "register_operand")
        (vec_merge:V32 (vec_duplicate:V32 (match_operand:<inner> 1 "register_operand"))
            (match_dup 0)
            (match_operand:SI 2 "const_int_operand")))]
  "TARGET_CP3" {
  /* Convert the lane index into a bitmask (1 << lane) for the internal pattern. */
  rtx lane_mask = GEN_INT(1 << INTVAL(operands[2]));
  emit_insn(gen_ee_movi_32_q_<mode>(operands[0], operands[1], lane_mask));
  DONE;
})

(define_expand "vec_init<mode><base>"
  [(match_operand:V128 0 "register_operand")
	(match_operand 1 "")]
  "TARGET_CP3" {
  /* Pass the target (operand 0) and the parallel rtx of values (operand 1) */
  esp32s3_expand_vector_init(operands[0], operands[1]);
  DONE;
})

;;=========================================================================
;; Load instructions.
;;=========================================================================
;; (LD.QR qu, as, imm) : Load with immediate offset
(define_insn "ld_qr_<mode>"
	[(set (match_operand:V128 0 "register_operand" "=v")
			(mem:V128 (plus:SI (match_operand:SI 1 "register_operand" "r")
					(match_operand:SI 2 "imm16f_operand" "i"))))]
	"TARGET_CP3"
	"LD.QR\t%0, %1, %2"
	[(set_attr "type" "load")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "IMM")
	(set_attr "length" "3")])

;; (EE.VLD.128.IP qu, as, imm16) :
(define_insn "ee_vld_128_ip_<mode>"
	[(set (match_operand:V128 0 "register_operand" "=v")
			(mem: V128 (match_operator:SI 3 "aligned_16_address"
					[(post_modify:SI (match_operand:SI 1 "register_operand" "+a")
							(plus:SI (match_dup 1)
									(match_operand:SI 2 "imm16_operand" "i")))])))]
	"TARGET_CP3"
	"EE.VLD.128.IP\t%0, %1, %2"
	[(set_attr "type" "load")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "IP")
	(set_attr "length" "3")])

;; (EE.VLD.128.XP qu, as, ad) : 128-bit Load with Register-Indexed Update
(define_insn "ee_vld_128_xp_<mode>"
	[(set (match_operand:V128 0 "register_operand" "=v")
			(mem:V128 (match_operator:SI 3 "aligned_16_address"
					[(post_modify:SI (match_operand:SI 1 "register_operand" "+a")
							(plus:SI (match_dup 1)
									(match_operand:SI 2 "register_operand" "a")))]))) ]
	"TARGET_CP3"
	"EE.VLD.128.XP\t%0, %1, %2"
	[(set_attr "type" "load")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "XP")
	(set_attr "length" "3")])

;; (EE.VLDBC.32 qu, as) : Broadcast Load 32-bit
(define_insn "ee_vldbc_32_<mode>"
	[(set (match_operand:V32 0 "register_operand" "=v")
			(vec_duplicate:V32 (mem:SI (match_operand:SI 1 "register_operand" "r"))))]
	"TARGET_CP3"
	"EE.VLDBC.32\t%0, %1"
	[(set_attr "type" "load")
	(set_attr "mode"  "<MODE>")
	(set_attr "pipe_op" "BC")
	(set_attr "length" "3")])

;; (EE.VLDBC.32.IP qu, as, imm)
(define_insn "ee_vldbc_32_ip_<mode>"
	[(set (match_operand:V32 0 "register_operand" "=v")
			(vec_duplicate:V32 (mem:SI (match_operator:SI 3 "aligned_4_address"
					[(post_modify:SI (match_operand:SI 1 "register_operand" "+a")
							(plus:SI (match_dup 1)
									(match_operand:SI 2 "imm4_operand" "i")))]))))]
	"TARGET_CP3"
	"EE.VLDBC.32.IP\t%0, %1, %2"
	[(set_attr "type" "load")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "IP")
	(set_attr "length" "3")])

;; (EE.VLDBC.32.XP qu, as, at) : 32-bit Broadcast with Register-Indexed Update
(define_insn "ee_vldbc_32_xp_<mode>"
	[(set (match_operand:V32 0 "register_operand" "=v")
			(vec_duplicate:V32 (mem:SI (match_operator:SI 3 "aligned_4_address"
					[(post_modify:SI (match_operand:SI 1 "register_operand" "+a")
							(plus:SI (match_dup 1)
											(match_operand:SI 2 "register_operand" "a")))]))))]
	"TARGET_CP3"
	"EE.VLDBC.32.XP\t%0, %1, %2"
	[(set_attr "type" "load")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "XP")
	(set_attr "length" "3")])

;; (EE.LDF.128.IP fu3, fu2, fu1, fu1, as, imm16f)
(define_insn "ee_ldf_128_ip"
	[(set (match_operand:SF 0 "register_operand" "=f")
        (mem:SF (post_modify:SI (match_operand:SI 4 "register_operand" "+a")
                (plus:SI (match_dup 4) 
												(match_operand:SI 5 "imm16f_operand" "i")))))
	(set (match_operand:SF 1 "register_operand" "=f")
        (mem:SF (plus:SI (match_dup 4) (const_int 4))))
	(set (match_operand:SF 2 "register_operand" "=f")
        (mem:SF (plus:SI (match_dup 4) (const_int 8))))
	(set (match_operand:SF 3 "register_operand" "=f")
        (mem:SF (plus:SI (match_dup 4) (const_int 12))))]
  "TARGET_CP3"
  "EE.LDF.128.IP\t%0, %1, %2, %3, %4, %5"
  [(set_attr "type" "fload")
	(set_attr "mode" "SF")
	(set_attr "pipe_op" "IP")
	(set_attr "length" "3")])

;;=========================================================================
;; Store Instructions.
;;=========================================================================
;; (ST.QR qs, as, imm) : Store with immediate offset
(define_insn "st_qr_<mode>"
	[(set (mem:V128 (plus:SI (match_operand:SI 0 "register_operand" "=r")
			(match_operand:SI 1 "imm16_operand" "i")))
			(match_operand:V128 2 "register_operand" "v"))]
	"TARGET_CP3"
	"ST.QR\t%2, %0, %1"
	[(set_attr "type" "store")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "IMM")
	(set_attr "length" "3")])

;; (EE.VST.128.IP qs, as, imm16) :
(define_insn "ee_vst_128_ip_<mode>"
	[(set (mem:V128 (match_operator:SI 3 "aligned_16_address"
			[(post_modify:SI (match_operand:SI 0 "register_operand" "+a")
					(plus:SI (match_dup 0)
							(match_operand:SI 1 "imm16_operand" "i")))]))
							(match_operand:V128 2 "register_operand" "v"))]
	"TARGET_CP3"
	"EE.VST.128.IP\t%2, %0, %1"
	[(set_attr "type" "store")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "IP")
	(set_attr "length" "3")])

;; (EE.VST.128.XP qs, as, ad) : 128-bit Store with Register-Indexed Update
(define_insn "ee_vst_128_xp_<mode>"
	[(set (mem:V128 (match_operator:SI 3 "aligned_16_address"
			[(post_modify:SI (match_operand:SI 0 "register_operand" "+a")
					(plus:SI (match_dup 0)
							(match_operand:SI 1 "register_operand" "a")))]))
							(match_operand:V128 2 "register_operand" "v"))]
	"TARGET_CP3"
	"EE.VST.128.XP\t%2, %0, %1"
	[(set_attr "type" "store")
	(set_attr "mode" "<MODE>")
	(set_attr "pipe_op" "XP")
	(set_attr "length" "3")])

;; (EE.STF.128.IP fv3, fv2, fv1, fv0, as, imm16f)
(define_insn "ee_stf_128_ip"
[(set (mem:SF (post_modify:SI (match_operand:SI 4 "register_operand" "+a")
                (plus:SI (match_dup 4) 
												(match_operand:SI 5 "imm16f_operand" "i"))))
        (match_operand:SF 0 "register_operand" "f"))
	(set (mem:SF (plus:SI (match_dup 4) (const_int 4)))
        (match_operand:SF 1 "register_operand" "f"))
	(set (mem:SF (plus:SI (match_dup 4) (const_int 8)))
        (match_operand:SF 2 "register_operand" "f"))
	(set (mem:SF (plus:SI (match_dup 4) (const_int 12)))
        (match_operand:SF 3 "register_operand" "f"))]
  "TARGET_CP3"
  "EE.STF.128.IP\t%0, %1, %2, %3, %4, %5"
  [(set_attr "type" "fstore")
	(set_attr "mode" "SF")
	(set_attr "pipe_op" "IP")
	(set_attr "length" "3")])

;;=========================================================================
;; Data Exchange Instructions.
;;=========================================================================
;; (MV.QR qu, qs) : Register-to-Register Move
(define_insn  "mv_qr_<mode>"
	[(set (match_operand:V128 0 "register_operand" "=v")
			(match_operand:V128 1 "register_operand" "v"))]
	"TARGET_CP3"
	"MV.QR\t%0, %1"
	[(set_attr "type" "move")
	(set_attr "mode" "<MODE>")
	(set_attr "length" "3")])

;; (EE.MOVI.32.A qs, as, sel4) : Copy 32-bit segment to AR register
(define_insn "ee_movi_32_a_<mode>"
[(set (match_operand:<inner> 0 "register_operand" "=r")
        (vec_select:<inner>
          (match_operand:V32 1 "register_operand" "v")
          (parallel [(match_operand:SI 2 "sel4_operand" "i")])))]
	"TARGET_CP3"
	"EE.MOVI.32.A\t%0, %1, %2"
	[(set_attr "type" "move")
	(set_attr "mode" "SI")
	(set_attr "length" "3")])

;; (EE.MOVI.32.Q qu, as, sel4) : Insert 32-bit AR value into QR segment
(define_insn "ee_movi_32_q_<mode>"
  [(set (match_operand:V32 0 "register_operand" "+v")
			(vec_merge:V32 (vec_duplicate:V32 (match_operand:<inner> 1 "register_operand" "r"))
          (match_dup 0)
          (match_operand:SI 2 "const_int_operand" "i")))]
  "TARGET_CP3" {
  /* mask is 1<<lane */
  int mask = INTVAL(operands[2]);
  int lane = __builtin_ctz(mask);
  operands[2] = GEN_INT(lane);

  return "EE.MOVI.32.Q\t%0, %1, %2"; }
	[(set_attr "type" "move")
	(set_attr "mode" "<MODE>")
	(set_attr "length" "3")])

;;=========================================================================
;; Arithmetic Instructions.
;;=========================================================================
;; (EE.VSUBS.S[8/16/32] qa, qx, qy)
(define_insn "ee_vsubs_s<v_sz>"
  [(set (match_operand:VINT 0 "register_operand" "=v")
			(ss_minus:VINT (match_operand:VINT 1 "register_operand" "v")
										(match_operand:VINT 2 "register_operand" "v")))]
  "TARGET_CP3"
  "EE.VSUBS.S<v_sz>\t%0, %1, %2"
  [(set_attr "type" "arith")
	(set_attr "mode" "<MODE>")
	(set_attr "length" "3")])

;; (EE.VSUBS.S[8/16/32].LD.INCP qu, as, qa, qx, qy)
(define_insn "ee_vsubs_s<v_sz>_ld_incp"
  [(parallel [
    ;; Memory Load to qu (%0) and Pointer Update as (%1)
    (set (match_operand:VINT 0 "register_operand" "=v")
      (mem:VINT (match_operator:SI 5 "aligned_16_address"
        [(post_modify:SI (match_operand:SI 1 "register_operand" "+a")
						(plus:SI (match_dup 1) (const_int 16)))])))
    ;; Vector Subtraction (qx - qy) to qa (%2)
    (set (match_operand:VINT 2 "register_operand" "=v")
				(ss_minus:VINT (match_operand:VINT 3 "register_operand" "v")
											(match_operand:VINT 4 "register_operand" "v")))])]
  "TARGET_CP3"
  "EE.VSUBS.S<v_sz>.LD.INCP\t%0, %1, %2, %3, %4"
  [(set_attr "type" "simd_load")
  (set_attr "mode" "<MODE>")
  (set_attr "length" "4")])

;; (EE.VSUBS.S[8/16/32].ST.INCP qv, as, qa, qx, qy)
(define_insn "ee_vsubs_s<v_sz>_st_incp"
  [(parallel [
			;; Memory Store to qv (%0) and Pointer Update as (%1)
			(set (mem:VINT (match_operator:SI 5 "aligned_16_address"
					[(post_modify:SI (match_operand:SI 1 "register_operand" "+a")
							(plus:SI (match_dup 1) (const_int 16)))]))
									(match_operand:VINT 0 "register_operand" "v"))
			;; Vector Subtraction (qx - qy) to qa (%2)
			(set (match_operand:VINT 2 "register_operand" "=v")
					(ss_minus:VINT (match_operand:VINT 3 "register_operand" "v")
												(match_operand:VINT 4 "register_operand" "v")))])]
  "TARGET_CP3"
  "EE.VSUBS.S<v_sz>.ST.INCP\t%0, %1, %2, %3, %4"
  [(set_attr "type" "simd_store")
  (set_attr "mode" "<MODE>")
  (set_attr "length" "4")])
