void *cm_find_shim(const char *name) {
	if (!strcmp(name, "__stack_chk_fail")) {
		return &cm_shim___stack_chk_fail;
	}
	else if (!strcmp(name, "AInputEvent_getSource")) {
		return &cm_shim_AInputEvent_getSource;
	}
	else if (!strcmp(name, "AInputEvent_getType")) {
		return &cm_shim_AInputEvent_getType;
	}
	else if (!strcmp(name, "AKeyEvent_getAction")) {
		return &cm_shim_AKeyEvent_getAction;
	}
	else if (!strcmp(name, "AKeyEvent_getKeyCode")) {
		return &cm_shim_AKeyEvent_getKeyCode;
	}
	else if (!strcmp(name, "AMotionEvent_getPointerCount")) {
		return &cm_shim_AMotionEvent_getPointerCount;
	}
	else if (!strcmp(name, "AMotionEvent_getAction")) {
		return &cm_shim_AMotionEvent_getAction;
	}
	else if (!strcmp(name, "AMotionEvent_getPointerId")) {
		return &cm_shim_AMotionEvent_getPointerId;
	}
	else if (!strcmp(name, "AMotionEvent_getX")) {
		return &cm_shim_AMotionEvent_getX;
	}
	else if (!strcmp(name, "AMotionEvent_getY")) {
		return &cm_shim_AMotionEvent_getY;
	}
	else if (!strcmp(name, "memcpy")) {
		return &cm_shim_memcpy;
	}
	else if (!strcmp(name, "eglMakeCurrent")) {
		return &cm_shim_eglMakeCurrent;
	}
	else if (!strcmp(name, "eglDestroySurface")) {
		return &cm_shim_eglDestroySurface;
	}
	else if (!strcmp(name, "eglGetDisplay")) {
		return &cm_shim_eglGetDisplay;
	}
	else if (!strcmp(name, "ANativeWindow_setBuffersGeometry")) {
		return &cm_shim_ANativeWindow_setBuffersGeometry;
	}
	else if (!strcmp(name, "eglCreateWindowSurface")) {
		return &cm_shim_eglCreateWindowSurface;
	}
	else if (!strcmp(name, "eglQuerySurface")) {
		return &cm_shim_eglQuerySurface;
	}
	else if (!strcmp(name, "eglSwapInterval")) {
		return &cm_shim_eglSwapInterval;
	}
	else if (!strcmp(name, "eglInitialize")) {
		return &cm_shim_eglInitialize;
	}
	else if (!strcmp(name, "eglChooseConfig")) {
		return &cm_shim_eglChooseConfig;
	}
	else if (!strcmp(name, "eglGetConfigAttrib")) {
		return &cm_shim_eglGetConfigAttrib;
	}
	else if (!strcmp(name, "eglCreateContext")) {
		return &cm_shim_eglCreateContext;
	}
	else if (!strcmp(name, "exit")) {
		return &cm_shim_exit;
	}
	else if (!strcmp(name, "ALooper_pollAll")) {
		return &cm_shim_ALooper_pollAll;
	}
	else if (!strcmp(name, "glBlendFunc")) {
		return &cm_shim_glBlendFunc;
	}
	else if (!strcmp(name, "eglSwapBuffers")) {
		return &cm_shim_eglSwapBuffers;
	}
	else if (!strcmp(name, "usleep")) {
		return &cm_shim_usleep;
	}
	else if (!strcmp(name, "glCreateShader")) {
		return &cm_shim_glCreateShader;
	}
	else if (!strcmp(name, "glGetError")) {
		return &cm_shim_glGetError;
	}
	else if (!strcmp(name, "glShaderSource")) {
		return &cm_shim_glShaderSource;
	}
	else if (!strcmp(name, "glDeleteShader")) {
		return &cm_shim_glDeleteShader;
	}
	else if (!strcmp(name, "glCompileShader")) {
		return &cm_shim_glCompileShader;
	}
	else if (!strcmp(name, "glGetShaderiv")) {
		return &cm_shim_glGetShaderiv;
	}
	else if (!strcmp(name, "glGetShaderInfoLog")) {
		return &cm_shim_glGetShaderInfoLog;
	}
	else if (!strcmp(name, "strncpy")) {
		return &cm_shim_strncpy;
	}
	else if (!strcmp(name, "strlen")) {
		return &cm_shim_strlen;
	}
	else if (!strcmp(name, "strstr")) {
		return &cm_shim_strstr;
	}
	else if (!strcmp(name, "fopen")) {
		return &cm_shim_fopen;
	}
	else if (!strcmp(name, "fread")) {
		return &cm_shim_fread;
	}
	else if (!strcmp(name, "fclose")) {
		return &cm_shim_fclose;
	}
	else if (!strcmp(name, "__errno")) {
		return &cm_shim___errno;
	}
	else if (!strcmp(name, "atoi")) {
		return &cm_shim_atoi;
	}
	else if (!strcmp(name, "strncmp")) {
		return &cm_shim_strncmp;
	}
	else if (!strcmp(name, "eglGetCurrentContext")) {
		return &cm_shim_eglGetCurrentContext;
	}
	else if (!strcmp(name, "eglQueryString")) {
		return &cm_shim_eglQueryString;
	}
	else if (!strcmp(name, "glGetString")) {
		return &cm_shim_glGetString;
	}
	else if (!strcmp(name, "__android_log_print")) {
		return &cm_shim___android_log_print;
	}
	else if (!strcmp(name, "eglGetProcAddress")) {
		return &cm_shim_eglGetProcAddress;
	}
	else if (!strcmp(name, "eglGetConfigs")) {
		return &cm_shim_eglGetConfigs;
	}
	else if (!strcmp(name, "strnlen")) {
		return &cm_shim_strnlen;
	}
	else if (!strcmp(name, "strtol")) {
		return &cm_shim_strtol;
	}
	else if (!strcmp(name, "dlopen")) {
		return &cm_shim_dlopen;
	}
	else if (!strcmp(name, "dlsym")) {
		return &cm_shim_dlsym;
	}
	else if (!strcmp(name, "sprintf")) {
		return &cm_shim_sprintf;
	}
	else if (!strcmp(name, "getpid")) {
		return &cm_shim_getpid;
	}
	else if (!strcmp(name, "sqrtf")) {
		return &cm_shim_sqrtf;
	}
	else if (!strcmp(name, "sinf")) {
		return &cm_shim_sinf;
	}
	else if (!strcmp(name, "cosf")) {
		return &cm_shim_cosf;
	}
	else if (!strcmp(name, "powf")) {
		return &cm_shim_powf;
	}
	else if (!strcmp(name, "strcmp")) {
		return &cm_shim_strcmp;
	}
	else if (!strcmp(name, "glClear")) {
		return &cm_shim_glClear;
	}
	else if (!strcmp(name, "glEnable")) {
		return &cm_shim_glEnable;
	}
	else if (!strcmp(name, "glPolygonOffset")) {
		return &cm_shim_glPolygonOffset;
	}
	else if (!strcmp(name, "glDisable")) {
		return &cm_shim_glDisable;
	}
	else if (!strcmp(name, "glStencilFunc")) {
		return &cm_shim_glStencilFunc;
	}
	else if (!strcmp(name, "glStencilOp")) {
		return &cm_shim_glStencilOp;
	}
	else if (!strcmp(name, "glColorMask")) {
		return &cm_shim_glColorMask;
	}
	else if (!strcmp(name, "glTexParameterf")) {
		return &cm_shim_glTexParameterf;
	}
	else if (!strcmp(name, "glCullFace")) {
		return &cm_shim_glCullFace;
	}
	else if (!strcmp(name, "glLineWidth")) {
		return &cm_shim_glLineWidth;
	}
	else if (!strcmp(name, "lrand48")) {
		return &cm_shim_lrand48;
	}
	else if (!strcmp(name, "memmove")) {
		return &cm_shim_memmove;
	}
	else if (!strcmp(name, "glScissor")) {
		return &cm_shim_glScissor;
	}
	else if (!strcmp(name, "memset")) {
		return &cm_shim_memset;
	}
	else if (!strcmp(name, "socket")) {
		return &cm_shim_socket;
	}
	else if (!strcmp(name, "setsockopt")) {
		return &cm_shim_setsockopt;
	}
	else if (!strcmp(name, "bind")) {
		return &cm_shim_bind;
	}
	else if (!strcmp(name, "getsockname")) {
		return &cm_shim_getsockname;
	}
	else if (!strcmp(name, "shutdown")) {
		return &cm_shim_shutdown;
	}
	else if (!strcmp(name, "close")) {
		return &cm_shim_close;
	}
	else if (!strcmp(name, "recvfrom")) {
		return &cm_shim_recvfrom;
	}
	else if (!strcmp(name, "sendto")) {
		return &cm_shim_sendto;
	}
	else if (!strcmp(name, "gethostbyname")) {
		return &cm_shim_gethostbyname;
	}
	else if (!strcmp(name, "getnameinfo")) {
		return &cm_shim_getnameinfo;
	}
	else if (!strcmp(name, "listen")) {
		return &cm_shim_listen;
	}
	else if (!strcmp(name, "accept")) {
		return &cm_shim_accept;
	}
	else if (!strcmp(name, "send")) {
		return &cm_shim_send;
	}
	else if (!strcmp(name, "read")) {
		return &cm_shim_read;
	}
	else if (!strcmp(name, "fcntl")) {
		return &cm_shim_fcntl;
	}
	else if (!strcmp(name, "connect")) {
		return &cm_shim_connect;
	}
	else if (!strcmp(name, "select")) {
		return &cm_shim_select;
	}
	else if (!strcmp(name, "lstat")) {
		return &cm_shim_lstat;
	}
	else if (!strcmp(name, "rename")) {
		return &cm_shim_rename;
	}
	else if (!strcmp(name, "opendir")) {
		return &cm_shim_opendir;
	}
	else if (!strcmp(name, "readdir")) {
		return &cm_shim_readdir;
	}
	else if (!strcmp(name, "closedir")) {
		return &cm_shim_closedir;
	}
	else if (!strcmp(name, "unlink")) {
		return &cm_shim_unlink;
	}
	else if (!strcmp(name, "rmdir")) {
		return &cm_shim_rmdir;
	}
	else if (!strcmp(name, "getcwd")) {
		return &cm_shim_getcwd;
	}
	else if (!strcmp(name, "mkdir")) {
		return &cm_shim_mkdir;
	}
	else if (!strcmp(name, "stat")) {
		return &cm_shim_stat;
	}
	else if (!strcmp(name, "fwrite")) {
		return &cm_shim_fwrite;
	}
	else if (!strcmp(name, "open")) {
		return &cm_shim_open;
	}
	else if (!strcmp(name, "fstat")) {
		return &cm_shim_fstat;
	}
	else if (!strcmp(name, "ftruncate")) {
		return &cm_shim_ftruncate;
	}
	else if (!strcmp(name, "write")) {
		return &cm_shim_write;
	}
	else if (!strcmp(name, "pread")) {
		return &cm_shim_pread;
	}
	else if (!strcmp(name, "pwrite")) {
		return &cm_shim_pwrite;
	}
	else if (!strcmp(name, "AAssetManager_open")) {
		return &cm_shim_AAssetManager_open;
	}
	else if (!strcmp(name, "AAsset_openFileDescriptor")) {
		return &cm_shim_AAsset_openFileDescriptor;
	}
	else if (!strcmp(name, "dup")) {
		return &cm_shim_dup;
	}
	else if (!strcmp(name, "fdopen")) {
		return &cm_shim_fdopen;
	}
	else if (!strcmp(name, "fseek")) {
		return &cm_shim_fseek;
	}
	else if (!strcmp(name, "AAsset_close")) {
		return &cm_shim_AAsset_close;
	}
	else if (!strcmp(name, "expf")) {
		return &cm_shim_expf;
	}
	else if (!strcmp(name, "time")) {
		return &cm_shim_time;
	}
	else if (!strcmp(name, "srand48")) {
		return &cm_shim_srand48;
	}
	else if (!strcmp(name, "acosf")) {
		return &cm_shim_acosf;
	}
	else if (!strcmp(name, "atan2f")) {
		return &cm_shim_atan2f;
	}
	else if (!strcmp(name, "asinf")) {
		return &cm_shim_asinf;
	}
	else if (!strcmp(name, "realloc")) {
		return &cm_shim_realloc;
	}
	else if (!strcmp(name, "free")) {
		return &cm_shim_free;
	}
	else if (!strcmp(name, "putc")) {
		return &cm_shim_putc;
	}
	else if (!strcmp(name, "printf")) {
		return &cm_shim_printf;
	}
	else if (!strcmp(name, "strtod")) {
		return &cm_shim_strtod;
	}
	else if (!strcmp(name, "strtoul")) {
		return &cm_shim_strtoul;
	}
	else if (!strcmp(name, "clock")) {
		return &cm_shim_clock;
	}
	else if (!strcmp(name, "strcspn")) {
		return &cm_shim_strcspn;
	}
	else if (!strcmp(name, "strcpy")) {
		return &cm_shim_strcpy;
	}
	else if (!strcmp(name, "strncat")) {
		return &cm_shim_strncat;
	}
	else if (!strcmp(name, "strcat")) {
		return &cm_shim_strcat;
	}
	else if (!strcmp(name, "strchr")) {
		return &cm_shim_strchr;
	}
	else if (!strcmp(name, "memcmp")) {
		return &cm_shim_memcmp;
	}
#ifdef USE_SYSTEM_SETJMP
	else if (!strcmp(name, "setjmp")) {
		return &cm_shim_setjmp;
	}
	else if (!strcmp(name, "longjmp")) {
		return &cm_shim_longjmp;
	}
#endif
	else if (!strcmp(name, "strcoll")) {
		return &cm_shim_strcoll;
	}
	else if (!strcmp(name, "floor")) {
		return &cm_shim_floor;
	}
	else if (!strcmp(name, "pow")) {
		return &cm_shim_pow;
	}
	else if (!strcmp(name, "fprintf")) {
		return &cm_shim_fprintf;
	}
	else if (!strcmp(name, "fputs")) {
		return &cm_shim_fputs;
	}
	else if (!strcmp(name, "fputc")) {
		return &cm_shim_fputc;
	}
	else if (!strcmp(name, "fgets")) {
		return &cm_shim_fgets;
	}
	else if (!strcmp(name, "strerror")) {
		return &cm_shim_strerror;
	}
	else if (!strcmp(name, "tmpfile")) {
		return &cm_shim_tmpfile;
	}
	else if (!strcmp(name, "getc")) {
		return &cm_shim_getc;
	}
	else if (!strcmp(name, "freopen")) {
		return &cm_shim_freopen;
	}
	else if (!strcmp(name, "ungetc")) {
		return &cm_shim_ungetc;
	}
	else if (!strcmp(name, "tan")) {
		return &cm_shim_tan;
	}
	else if (!strcmp(name, "tanh")) {
		return &cm_shim_tanh;
	}
	else if (!strcmp(name, "sqrt")) {
		return &cm_shim_sqrt;
	}
	else if (!strcmp(name, "sin")) {
		return &cm_shim_sin;
	}
	else if (!strcmp(name, "sinh")) {
		return &cm_shim_sinh;
	}
	else if (!strcmp(name, "modf")) {
		return &cm_shim_modf;
	}
	else if (!strcmp(name, "log")) {
		return &cm_shim_log;
	}
	else if (!strcmp(name, "log10")) {
		return &cm_shim_log10;
	}
	else if (!strcmp(name, "frexp")) {
		return &cm_shim_frexp;
	}
	else if (!strcmp(name, "fmod")) {
		return &cm_shim_fmod;
	}
	else if (!strcmp(name, "exp")) {
		return &cm_shim_exp;
	}
	else if (!strcmp(name, "cos")) {
		return &cm_shim_cos;
	}
	else if (!strcmp(name, "cosh")) {
		return &cm_shim_cosh;
	}
	else if (!strcmp(name, "ceil")) {
		return &cm_shim_ceil;
	}
	else if (!strcmp(name, "atan")) {
		return &cm_shim_atan;
	}
	else if (!strcmp(name, "atan2")) {
		return &cm_shim_atan2;
	}
	else if (!strcmp(name, "asin")) {
		return &cm_shim_asin;
	}
	else if (!strcmp(name, "acos")) {
		return &cm_shim_acos;
	}
	else if (!strcmp(name, "difftime")) {
		return &cm_shim_difftime;
	}
	else if (!strcmp(name, "remove")) {
		return &cm_shim_remove;
	}
	else if (!strcmp(name, "getenv")) {
		return &cm_shim_getenv;
	}
	else if (!strcmp(name, "ldexp")) {
		return &cm_shim_ldexp;
	}
	else if (!strcmp(name, "setlocale")) {
		return &cm_shim_setlocale;
	}
	else if (!strcmp(name, "fflush")) {
		return &cm_shim_fflush;
	}
	else if (!strcmp(name, "tmpnam")) {
		return &cm_shim_tmpnam;
	}
	else if (!strcmp(name, "strrchr")) {
		return &cm_shim_strrchr;
	}
	else if (!strcmp(name, "setvbuf")) {
		return &cm_shim_setvbuf;
	}
	else if (!strcmp(name, "ftell")) {
		return &cm_shim_ftell;
	}
	else if (!strcmp(name, "strpbrk")) {
		return &cm_shim_strpbrk;
	}
	else if (!strcmp(name, "memchr")) {
		return &cm_shim_memchr;
	}
	else if (!strcmp(name, "mktime")) {
		return &cm_shim_mktime;
	}
	else if (!strcmp(name, "clearerr")) {
		return &cm_shim_clearerr;
	}
	else if (!strcmp(name, "fscanf")) {
		return &cm_shim_fscanf;
	}
	else if (!strcmp(name, "localtime")) {
		return &cm_shim_localtime;
	}
	else if (!strcmp(name, "strftime")) {
		return &cm_shim_strftime;
	}
	else if (!strcmp(name, "gmtime")) {
		return &cm_shim_gmtime;
	}
	else if (!strcmp(name, "putchar")) {
		return &cm_shim_putchar;
	}
	else if (!strcmp(name, "floorf")) {
		return &cm_shim_floorf;
	}
	else if (!strcmp(name, "ceilf")) {
		return &cm_shim_ceilf;
	}
	else if (!strcmp(name, "qsort")) {
		return &cm_shim_qsort;
	}
	else if (!strcmp(name, "rint")) {
		return &cm_shim_rint;
	}
	else if (!strcmp(name, "logf")) {
		return &cm_shim_logf;
	}
	else if (!strcmp(name, "glDeleteTextures")) {
		return &cm_shim_glDeleteTextures;
	}
	else if (!strcmp(name, "glGenTextures")) {
		return &cm_shim_glGenTextures;
	}
	else if (!strcmp(name, "glBindTexture")) {
		return &cm_shim_glBindTexture;
	}
	else if (!strcmp(name, "glPixelStorei")) {
		return &cm_shim_glPixelStorei;
	}
	else if (!strcmp(name, "glTexImage2D")) {
		return &cm_shim_glTexImage2D;
	}
	else if (!strcmp(name, "glTexParameteri")) {
		return &cm_shim_glTexParameteri;
	}
	else if (!strcmp(name, "glTexSubImage2D")) {
		return &cm_shim_glTexSubImage2D;
	}
	else if (!strcmp(name, "glCompressedTexImage2D")) {
		return &cm_shim_glCompressedTexImage2D;
	}
	else if (!strcmp(name, "tanf")) {
		return &cm_shim_tanf;
	}
	else if (!strcmp(name, "glDeleteBuffers")) {
		return &cm_shim_glDeleteBuffers;
	}
	else if (!strcmp(name, "glGenBuffers")) {
		return &cm_shim_glGenBuffers;
	}
	else if (!strcmp(name, "glBindBuffer")) {
		return &cm_shim_glBindBuffer;
	}
	else if (!strcmp(name, "glBufferData")) {
		return &cm_shim_glBufferData;
	}
	else if (!strcmp(name, "glBufferSubData")) {
		return &cm_shim_glBufferSubData;
	}
	else if (!strcmp(name, "glViewport")) {
		return &cm_shim_glViewport;
	}
	else if (!strcmp(name, "glIsEnabled")) {
		return &cm_shim_glIsEnabled;
	}
	else if (!strcmp(name, "glEnableVertexAttribArray")) {
		return &cm_shim_glEnableVertexAttribArray;
	}
	else if (!strcmp(name, "glVertexAttribPointer")) {
		return &cm_shim_glVertexAttribPointer;
	}
	else if (!strcmp(name, "glDisableVertexAttribArray")) {
		return &cm_shim_glDisableVertexAttribArray;
	}
	else if (!strcmp(name, "glActiveTexture")) {
		return &cm_shim_glActiveTexture;
	}
	else if (!strcmp(name, "glDepthMask")) {
		return &cm_shim_glDepthMask;
	}
	else if (!strcmp(name, "glUseProgram")) {
		return &cm_shim_glUseProgram;
	}
	else if (!strcmp(name, "glDrawArrays")) {
		return &cm_shim_glDrawArrays;
	}
	else if (!strcmp(name, "glDrawElements")) {
		return &cm_shim_glDrawElements;
	}
	else if (!strcmp(name, "glClearColor")) {
		return &cm_shim_glClearColor;
	}
	else if (!strcmp(name, "glGenFramebuffers")) {
		return &cm_shim_glGenFramebuffers;
	}
	else if (!strcmp(name, "glBindFramebuffer")) {
		return &cm_shim_glBindFramebuffer;
	}
	else if (!strcmp(name, "glFramebufferTexture2D")) {
		return &cm_shim_glFramebufferTexture2D;
	}
	else if (!strcmp(name, "glGenRenderbuffers")) {
		return &cm_shim_glGenRenderbuffers;
	}
	else if (!strcmp(name, "glBindRenderbuffer")) {
		return &cm_shim_glBindRenderbuffer;
	}
	else if (!strcmp(name, "glRenderbufferStorage")) {
		return &cm_shim_glRenderbufferStorage;
	}
	else if (!strcmp(name, "glFramebufferRenderbuffer")) {
		return &cm_shim_glFramebufferRenderbuffer;
	}
	else if (!strcmp(name, "glCheckFramebufferStatus")) {
		return &cm_shim_glCheckFramebufferStatus;
	}
	else if (!strcmp(name, "glGetIntegerv")) {
		return &cm_shim_glGetIntegerv;
	}
	else if (!strcmp(name, "sscanf")) {
		return &cm_shim_sscanf;
	}
	else if (!strcmp(name, "abort")) {
		return &cm_shim_abort;
	}
	else if (!strcmp(name, "malloc")) {
		return &cm_shim_malloc;
	}
	else if (!strcmp(name, "snprintf")) {
		return &cm_shim_snprintf;
	}
	else if (!strcmp(name, "glGetUniformLocation")) {
		return &cm_shim_glGetUniformLocation;
	}
	else if (!strcmp(name, "glGetAttribLocation")) {
		return &cm_shim_glGetAttribLocation;
	}
	else if (!strcmp(name, "glCreateProgram")) {
		return &cm_shim_glCreateProgram;
	}
	else if (!strcmp(name, "glAttachShader")) {
		return &cm_shim_glAttachShader;
	}
	else if (!strcmp(name, "glLinkProgram")) {
		return &cm_shim_glLinkProgram;
	}
	else if (!strcmp(name, "glDeleteProgram")) {
		return &cm_shim_glDeleteProgram;
	}
	else if (!strcmp(name, "glDetachShader")) {
		return &cm_shim_glDetachShader;
	}
	else if (!strcmp(name, "glUniform1i")) {
		return &cm_shim_glUniform1i;
	}
	else if (!strcmp(name, "glUniform1f")) {
		return &cm_shim_glUniform1f;
	}
	else if (!strcmp(name, "glUniform3fv")) {
		return &cm_shim_glUniform3fv;
	}
	else if (!strcmp(name, "glUniform4f")) {
		return &cm_shim_glUniform4f;
	}
	else if (!strcmp(name, "glUniform2fv")) {
		return &cm_shim_glUniform2fv;
	}
	else if (!strcmp(name, "glUniform4fv")) {
		return &cm_shim_glUniform4fv;
	}
	else if (!strcmp(name, "glUniformMatrix4fv")) {
		return &cm_shim_glUniformMatrix4fv;
	}
	else if (!strcmp(name, "gettimeofday")) {
		return &cm_shim_gettimeofday;
	}
	else if (!strcmp(name, "__pthread_cleanup_push")) {
		return &cm_shim___pthread_cleanup_push;
	}
	else if (!strcmp(name, "__pthread_cleanup_pop")) {
		return &cm_shim___pthread_cleanup_pop;
	}
	else if (!strcmp(name, "pthread_self")) {
		return &cm_shim_pthread_self;
	}
	else if (!strcmp(name, "pthread_attr_init")) {
		return &cm_shim_pthread_attr_init;
	}
	else if (!strcmp(name, "pthread_attr_setdetachstate")) {
		return &cm_shim_pthread_attr_setdetachstate;
	}
	else if (!strcmp(name, "pthread_attr_setstacksize")) {
		return &cm_shim_pthread_attr_setstacksize;
	}
	else if (!strcmp(name, "pthread_create")) {
		return &cm_shim_pthread_create;
	}
	else if (!strcmp(name, "sched_yield")) {
		return &cm_shim_sched_yield;
	}
	else if (!strcmp(name, "pthread_mutexattr_init")) {
		return &cm_shim_pthread_mutexattr_init;
	}
	else if (!strcmp(name, "pthread_mutexattr_settype")) {
		return &cm_shim_pthread_mutexattr_settype;
	}
	else if (!strcmp(name, "pthread_mutex_init")) {
		return &cm_shim_pthread_mutex_init;
	}
	else if (!strcmp(name, "pthread_mutex_destroy")) {
		return &cm_shim_pthread_mutex_destroy;
	}
	else if (!strcmp(name, "pthread_mutex_trylock")) {
		return &cm_shim_pthread_mutex_trylock;
	}
	else if (!strcmp(name, "pthread_mutex_lock")) {
		return &cm_shim_pthread_mutex_lock;
	}
	else if (!strcmp(name, "pthread_mutex_unlock")) {
		return &cm_shim_pthread_mutex_unlock;
	}
	else if (!strcmp(name, "pthread_cond_init")) {
		return &cm_shim_pthread_cond_init;
	}
	else if (!strcmp(name, "pthread_cond_destroy")) {
		return &cm_shim_pthread_cond_destroy;
	}
	else if (!strcmp(name, "pthread_cond_wait")) {
		return &cm_shim_pthread_cond_wait;
	}
	else if (!strcmp(name, "pthread_cond_broadcast")) {
		return &cm_shim_pthread_cond_broadcast;
	}
	else if (!strcmp(name, "sem_destroy")) {
		return &cm_shim_sem_destroy;
	}
	else if (!strcmp(name, "sem_init")) {
		return &cm_shim_sem_init;
	}
	else if (!strcmp(name, "sem_post")) {
		return &cm_shim_sem_post;
	}
	else if (!strcmp(name, "sem_wait")) {
		return &cm_shim_sem_wait;
	}
	else if (!strcmp(name, "atoll")) {
		return &cm_shim_atoll;
	}
	else if (!strcmp(name, "log10f")) {
		return &cm_shim_log10f;
	}
	else if (!strcmp(name, "AInputQueue_getEvent")) {
		return &cm_shim_AInputQueue_getEvent;
	}
	else if (!strcmp(name, "AInputQueue_preDispatchEvent")) {
		return &cm_shim_AInputQueue_preDispatchEvent;
	}
	else if (!strcmp(name, "AInputQueue_finishEvent")) {
		return &cm_shim_AInputQueue_finishEvent;
	}
	else if (!strcmp(name, "AConfiguration_new")) {
		return &cm_shim_AConfiguration_new;
	}
	else if (!strcmp(name, "AConfiguration_fromAssetManager")) {
		return &cm_shim_AConfiguration_fromAssetManager;
	}
	else if (!strcmp(name, "AConfiguration_getLanguage")) {
		return &cm_shim_AConfiguration_getLanguage;
	}
	else if (!strcmp(name, "AConfiguration_getCountry")) {
		return &cm_shim_AConfiguration_getCountry;
	}
	else if (!strcmp(name, "ALooper_prepare")) {
		return &cm_shim_ALooper_prepare;
	}
	else if (!strcmp(name, "ALooper_addFd")) {
		return &cm_shim_ALooper_addFd;
	}
	else if (!strcmp(name, "AInputQueue_detachLooper")) {
		return &cm_shim_AInputQueue_detachLooper;
	}
	else if (!strcmp(name, "AConfiguration_delete")) {
		return &cm_shim_AConfiguration_delete;
	}
	else if (!strcmp(name, "AInputQueue_attachLooper")) {
		return &cm_shim_AInputQueue_attachLooper;
	}
	else if (!strcmp(name, "pipe")) {
		return &cm_shim_pipe;
	}
	else if (!strcmp(name, "munmap")) {
		return &cm_shim_munmap;
	}
	else if (!strcmp(name, "pthread_key_delete")) {
		return &cm_shim_pthread_key_delete;
	}
	else if (!strcmp(name, "pthread_getspecific")) {
		return &cm_shim_pthread_getspecific;
	}
	else if (!strcmp(name, "pthread_setspecific")) {
		return &cm_shim_pthread_setspecific;
	}
	else if (!strcmp(name, "mmap")) {
		return &cm_shim_mmap;
	}
	else if (!strcmp(name, "pthread_key_create")) {
		return &cm_shim_pthread_key_create;
	}
	else if (!strcmp(name, "__assert2")) {
		return &cm_shim___assert2;
	}
	else if (!strcmp(name, "dlclose")) {
		return &cm_shim_dlclose;
	}
	else if (!strcmp(name, "pthread_once")) {
		return &cm_shim_pthread_once;
	}
	else if (!strcmp(name, "dl_iterate_phdr")) {
		return &cm_shim_dl_iterate_phdr;
	}
	else if (!strcmp(name, "system")) {
		return &cm_shim_system;
	}
	else if (!strcmp(name, "puts")) {
		return &cm_shim_puts;
	}

	return NULL;
}
