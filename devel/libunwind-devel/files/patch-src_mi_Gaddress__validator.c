--- src/mi/Gaddress_validator.c.orig	2026-12-10 14:09:18 UTC
+++ src/mi/Gaddress_validator.c
@@ -43,10 +43,15 @@ _open_pipe (int fds[2])
 _open_pipe (int fds[2])
 {
 #ifdef HAVE_PIPE2
-  return pipe2 (fds, O_CLOEXEC);
+  int ret = pipe2 (fds, O_CLOEXEC);
+  if (ret < 0)
+    Debug (1, "_open_pipe: pipe failed with errno %d %s\n", errno, strerror(errno));
+  return ret;
 #else
-  if (pipe (fds) < 0)
+  if (pipe (fds) < 0) {
+    Debug (1, "_open_pipe: pipe failed with errno %d %s\n", errno, strerror(errno));
     return -1;
+  }
   /* Racy against a concurrent fork+exec, which may briefly inherit them. */
   fcntl (fds[0], F_SETFD, FD_CLOEXEC);
   fcntl (fds[1], F_SETFD, FD_CLOEXEC);
