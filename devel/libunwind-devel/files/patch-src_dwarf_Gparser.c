--- src/dwarf/Gparser.c.orig	2026-12-10 14:09:18 UTC
+++ src/dwarf/Gparser.c
@@ -867,11 +867,13 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
   dwarf_loc_t cfa_loc;
   int i, ret;
 
+  Debug (1, "apply_reg_state: enter\n");
+
   /* In the case that we have incorrect CFI, the return address column may be
    * outside the valid range of data and will read invalid data.  Protect
    * against the errant read and indicate that we have a bad frame.  */
   if (rs->ret_addr_column >= DWARF_NUM_PRESERVED_REGS) {
-    Dprintf ("%s: return address entry %zu is outside of range of CIE",
+    Debug (1, "%s: return address entry %zu is outside of range of CIE",
              __FUNCTION__, rs->ret_addr_column);
     return -UNW_EBADFRAME;
   }
@@ -896,8 +898,10 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
       else
         {
           regnum = dwarf_to_unw_regnum ((unw_regnum_t) rs->reg.val[DWARF_CFA_REG_COLUMN]);
-          if ((ret = unw_get_reg (dwarf_to_cursor(c), regnum, &cfa)) < 0)
+          if ((ret = unw_get_reg (dwarf_to_cursor(c), regnum, &cfa)) < 0) {
+            Debug (1, "apply_reg_state: unw_get_reg(regnum=%d) -> %d\n", regnum, ret);
             return ret;
+          }
         }
       cfa += rs->reg.val[DWARF_CFA_OFF_COLUMN];
     }
@@ -913,8 +917,10 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
       /* the stack before DW_CFA_def_cfa_expression evaluation. We push on a */
       /* dummy value (0) to keep the eval_location_expr function consistent. */
       if ((ret = eval_location_expr (c, 0, rs->reg.where[DWARF_CFA_REG_COLUMN],
-                                     addr, &cfa_loc)) < 0)
+                                     addr, &cfa_loc)) < 0) {
+        Debug (1, "apply_reg_state: 919:eval_location_expr -> %d\n", ret);
         return ret;
+      }
       /* the returned location better be a memory location... */
       if (DWARF_IS_REG_LOC (cfa_loc))
         return -UNW_EBADFRAME;
@@ -965,8 +971,10 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
           /* The dwarf standard requires the current CFA to be pushed on the */
           /* stack before DW_CFA_expression evaluation. */
           if ((ret = eval_location_expr (c, cfa, rs->reg.where[i], addr,
-                                         new_loc + i)) < 0)
+                                         new_loc + i)) < 0) {
+            Debug (1, "apply_reg_state: 969:eval_location_expr -> %d\n", ret);
             return ret;
+          }
           break;
 
         case DWARF_WHERE_VAL_EXPR:
@@ -975,8 +983,10 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
           /* The dwarf standard requires the current CFA to be pushed on the */
           /* stack before DW_CFA_val_expression evaluation. */
           if ((ret = eval_location_expr (c, cfa, rs->reg.where[i], addr,
-                                         new_loc + i)) < 0)
+                                         new_loc + i)) < 0) {
+            Debug (1, "apply_reg_state: 981:eval_location_expr -> %d\n", ret);
             return ret;
+          }
           new_loc[i] = DWARF_VAL_LOC (c, DWARF_GET_LOC (new_loc[i]));
           break;
         }
@@ -988,19 +998,23 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
   /* DWARF spec says undefined return address location means end of stack. */
   if (DWARF_IS_NULL_LOC (c->loc[rs->ret_addr_column]))
     {
+      Debug (1, "apply_reg_state: DWARF_IS_NULL_LOC\n");
       c->ip = 0;
     }
   else
   {
     ret = dwarf_get (c, c->loc[rs->ret_addr_column], &ip);
-    if (ret < 0)
+    if (ret < 0) {
+      Debug (1, "apply_reg_state: dwarf_get -> %d\n", ret);
       return ret;
+    }
 #ifdef UNW_TARGET_AARCH64
     if (aarch64_get_ra_sign_state(rs))
       {
         ip = tdep_strip_ptrauth_insn_mask ((unw_cursor_t*)c, ip);
       }
 #endif
+    Debug (1, "apply_reg_state: else: c->ip -> %d\n", c->ip);
     c->ip = ip;
   }
   ret = (c->ip != 0) ? 1 : 0;
@@ -1008,7 +1022,7 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
   /* XXX: check for ip to be code_aligned */
   if (c->ip == prev_ip && c->cfa == prev_cfa)
     {
-      Dprintf ("%s: ip and cfa unchanged; stopping here (ip=0x%lx)\n",
+      Debug (1, "%s: ip and cfa unchanged; stopping here (ip=0x%lx)\n",
                __FUNCTION__, (long) c->ip);
       return -UNW_EBADFRAME;
     }
@@ -1016,6 +1030,7 @@ apply_reg_state (struct dwarf_cursor *c, struct dwarf_
   if (c->stash_frames)
     tdep_stash_frame (c, rs);
 
+  Debug (1, "apply_reg_state: returning -> %d\n", ret);
   return ret;
 }
 
@@ -1028,6 +1043,8 @@ find_reg_state (struct dwarf_cursor *c, dwarf_state_re
   int ret = 0;
   intrmask_t saved_mask;
 
+  Debug (1, "find_reg_state: enter\n");
+
   if ((cache = get_rs_cache(c->as, &saved_mask)) &&
       (rs = rs_lookup(cache, c)))
     {
@@ -1035,6 +1052,7 @@ find_reg_state (struct dwarf_cursor *c, dwarf_state_re
       unsigned short index = (unsigned short) (rs - cache->buckets);
       c->use_prev_instr = cache->links[index].use_prev_instr;
       memcpy (&sr->rs_current, rs, sizeof (*rs));
+      Debug (1, "find_reg_state: cache branch\n");
     }
   else
     {
@@ -1050,6 +1068,7 @@ find_reg_state (struct dwarf_cursor *c, dwarf_state_re
       assert (!cache);
 
       ret = fetch_proc_info (c, c->ip);
+      Debug (1, "find_reg_state: fetch_proc_info -> %d\n", ret);
       int next_use_prev_instr = c->use_prev_instr;
       if (ret >= 0)
 	{
@@ -1065,6 +1084,7 @@ find_reg_state (struct dwarf_cursor *c, dwarf_state_re
 	  next_use_prev_instr = ! dci->signal_frame;
 #endif
 	  ret = create_state_record_for (c, sr, c->ip);
+      Debug (1, "find_reg_state: create_state_record_for -> %d\n", ret);
 	}
       put_unwind_info (c, &c->pi);
       c->use_prev_instr = next_use_prev_instr;
@@ -1112,6 +1132,7 @@ find_reg_state (struct dwarf_cursor *c, dwarf_state_re
 	}
       put_rs_cache (c->as, cache, &saved_mask);
     }
+  Debug (1, "find_reg_state: returning -> %d\n", ret);
   return ret;
 }
 
