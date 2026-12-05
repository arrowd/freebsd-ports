--- src/runtime/src/coreclr/pal/src/exception/seh-unwind.cpp.orig	2026-10-29 14:29:54 UTC
+++ src/runtime/src/coreclr/pal/src/exception/seh-unwind.cpp
@@ -708,6 +708,8 @@ BOOL PAL_VirtualUnwind(CONTEXT *context, KNONVOLATILE_
 
     if (st < 0)
     {
+        puts ("===> aaa");
+        abort();
         return FALSE;
     }
 #endif
@@ -717,6 +719,8 @@ BOOL PAL_VirtualUnwind(CONTEXT *context, KNONVOLATILE_
     st = unw_init_local(&cursor, &unwContext);
     if (st < 0)
     {
+        puts ("===> bbb");
+        abort();
         return FALSE;
     }
 
@@ -732,6 +736,8 @@ BOOL PAL_VirtualUnwind(CONTEXT *context, KNONVOLATILE_
     }
     else if (st < 0)
     {
+        puts ("===> ccc");
+        abort();
         return FALSE;
     }
 
