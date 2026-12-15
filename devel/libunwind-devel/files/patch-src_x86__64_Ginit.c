--- src/x86_64/Ginit.c.orig	2026-12-10 14:09:18 UTC
+++ src/x86_64/Ginit.c
@@ -73,7 +73,18 @@ get_dyn_info_list_addr (unw_addr_space_t as UNUSED, un
   return 0;
 }
 
+/* Return whether the word at addr lies entirely within *uc.  */
+static inline int
+in_uc (const ucontext_t *uc, unw_word_t addr)
+{
+  unw_word_t start = (unw_word_t) uc;
 
+  return uc != NULL
+         && addr >= start
+         && addr - start <= sizeof (*uc) - sizeof (unw_word_t);
+}
+
+
 static int
 access_mem (unw_addr_space_t as UNUSED, unw_word_t addr, unw_word_t *val, int write,
             void *arg)
@@ -87,8 +98,9 @@ access_mem (unw_addr_space_t as UNUSED, unw_word_t add
     {
       /* validate address */
       if (unlikely (AS_ARG_GET_VALIDATE(arg))
+          && !in_uc (AS_ARG_GET_UC_PTR(arg), addr)
           && unlikely (!unw_address_is_valid (addr, sizeof (unw_word_t)))) {
-        Debug (16, "mem[%016lx] -> invalid\n", addr);
+        Debug (1, "mem[%016lx] -> invalid\n", addr);
         return -1;
       }
       memcpy (val, (void *) addr, sizeof(unw_word_t));
