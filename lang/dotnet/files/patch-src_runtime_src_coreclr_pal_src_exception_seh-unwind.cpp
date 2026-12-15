--- src/runtime/src/coreclr/pal/src/exception/seh-unwind.cpp.orig	2026-10-29 14:29:54 UTC
+++ src/runtime/src/coreclr/pal/src/exception/seh-unwind.cpp
@@ -708,15 +708,20 @@ BOOL PAL_VirtualUnwind(CONTEXT *context, KNONVOLATILE_
 
     if (st < 0)
     {
+        puts ("===> aaa");
+        abort();
         return FALSE;
     }
 #endif
 
     WinContextToUnwindContext(context, &unwContext);
 
+    void* unwContextAddr = (void *)&unwContext;
     st = unw_init_local(&cursor, &unwContext);
     if (st < 0)
     {
+        puts ("===> bbb");
+        abort();
         return FALSE;
     }
 
@@ -732,6 +737,9 @@ BOOL PAL_VirtualUnwind(CONTEXT *context, KNONVOLATILE_
     }
     else if (st < 0)
     {
+        printf("===> %p\n", unwContextAddr);
+        puts ("===> ccc");
+        abort();
         return FALSE;
     }
 
