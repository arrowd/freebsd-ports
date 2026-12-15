--- src/mi/Gaddress_validator.c.orig	2026-12-10 14:09:18 UTC
+++ src/mi/Gaddress_validator.c
@@ -62,6 +62,7 @@ _write_validate (unw_word_t addr)
 {
   int fds[2];
   long ret;
+  int err;
 
   if (_open_pipe (fds) != 0)
     return false;
@@ -77,9 +78,16 @@ _write_validate (unw_word_t addr)
     }
   while (ret < 0 && errno == EINTR);
 
+  err = errno;
+
   close (fds[0]);
   close (fds[1]);
-  return ret > 0;
+
+  if (ret > 0)
+    return true;
+
+  Debug (1, "write(%#lx) failed: ret=%ld errno=%d\n", (long) addr, ret, err);
+  return false;
 }
 
 
