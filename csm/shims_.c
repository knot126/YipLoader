#include <inttypes.h>
#include <time.h>
#include <semaphore.h>
#include <pthread.h>
#include <dlfcn.h>
#include <netdb.h>
#include <stdio.h>
#include <GLES2/gl2.h>
#include <EGL/egl.h>
#include <dirent.h>
#include <setjmp.h>
#include <sys/types.h>
#include <unistd.h>

#define ANDROID_ABI __attribute__ ((sysv_abi))

int cm_shim_closedir(DIR *dir) {
	return closedir(dir);
}

DIR* cm_shim_opendir(const char *path) {
	return opendir(path);
}

struct dirent* cm_shim_readdir(DIR *dir) {
	return readdir(dir);
}

int cm_shim_sem_post(sem_t *sem) {
	return sem_post(sem);
}

int cm_shim_sem_init(sem_t *sem, int pshared, unsigned int value) {
	return sem_init(sem, pshared, value);
}

int cm_shim_sem_destroy(sem_t *sem) {
	return sem_destroy(sem);
}

int cm_shim_sem_wait(sem_t *sem) {
	return sem_wait(sem);
}

time_t cm_shim_mktime(struct tm *time) {
	return mktime(time);
}

size_t cm_shim_strftime(char *param1, size_t param2, const char *param3, const struct tm *param4) {
	return strftime(param1, param2, param3, param4);
}

clock_t cm_shim_clock(void) {
	return clock();
}

struct tm* cm_shim_localtime(const time_t *arg) {
	return localtime(arg);
}

struct tm* cm_shim_gmtime(const time_t *arg) {
	return gmtime(arg);
}

time_t cm_shim_time(time_t *arg) {
	return time(arg);
}

double cm_shim_difftime(time_t a, time_t b) {
	return difftime(a, b);
}

char* cm_shim_setlocale(int param1, const char *param2) {
	return setlocale(param1, param2);
}

int cm_shim_pthread_mutex_destroy(pthread_mutex_t *mutex) {
	return pthread_mutex_destroy(mutex);
}

int cm_shim_pthread_mutex_lock(pthread_mutex_t *mutex) {
	return pthread_mutex_lock(mutex);
}

typedef struct __pthread_cleanup_t __pthread_cleanup_t;

void cm_shim___pthread_cleanup_pop(__pthread_cleanup_t *param1, int param2) {
	fprintf(stderr, "pthread_cleanup_pop\n");
}

int cm_shim_pthread_mutexattr_init(pthread_mutexattr_t *mutexattr) {
	return pthread_mutexattr_init(mutexattr);
}

int cm_shim_pthread_mutex_init(pthread_mutex_t *mtx, const pthread_mutexattr_t *attr) {
	return pthread_mutex_init(mtx, attr);
}

typedef void *__pthread_cleanup_func_t;

void cm_shim___pthread_cleanup_push(__pthread_cleanup_t* c, __pthread_cleanup_func_t f /* ?? */, void *unk) {
}

int cm_shim_pthread_attr_setstacksize(pthread_attr_t *attr, size_t stack_size) {
	return pthread_attr_setstacksize(attr, stack_size);
}

int cm_shim_pthread_mutexattr_settype(pthread_mutexattr_t *mtx, int param) {
	return pthread_mutexattr_settype(mtx, param);
}

int cm_shim_pthread_mutex_trylock(pthread_mutex_t *mtx) {
	return pthread_mutex_trylock(mtx);
}

int cm_shim_pthread_cond_destroy(pthread_cond_t *cond) {
	return pthread_cond_destroy(cond);
}

int cm_shim_pthread_key_delete(pthread_key_t key) {
	return pthread_key_delete(key);
}


int cm_shim_pthread_create(pthread_t *thrd, pthread_attr_t const *attr, void *(*func)(void*), void *user) {
	return pthread_create(thrd, attr, func, user);
}

void* cm_shim_pthread_getspecific(pthread_key_t key) {
	return pthread_getspecific(key);
}

int cm_shim_pthread_setspecific(pthread_key_t key, const void *param) {
	return pthread_setspecific(key, param);
}

int cm_shim_pthread_once(pthread_once_t *once, void(*func)(void)) {
	return pthread_once(once, func);
}

int cm_shim_pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex) {
	return pthread_cond_wait(cond, mutex);
}

int cm_shim_pthread_attr_init(pthread_attr_t*) {
}

int cm_shim_pthread_mutex_unlock(pthread_mutex_t*) {
}


int cm_shim_pthread_key_create(pthread_key_t*, cm_shim_void(*)(void*)) {
}

int cm_shim_pthread_attr_setdetachstate(pthread_attr_t*, int) {
}

int cm_shim_pthread_cond_init(pthread_cond_t*, const pthread_condattr_t*) {
}


int cm_shim_pthread_cond_broadcast(pthread_cond_t*) {
}


pthread_t cm_shim_pthread_self(void) {
}

void cm_shim___assert2(const char *, int, const char *, const char *) {
}


int cm_shim_dl_iterate_phdr(cm_shim_int(*)(struct dl_phdr_info*, size_t, void*), void*){
}

double	cm_shim_ldexp(double, int) {
}

double	cm_shim_modf(double, double *) {
}

float	cm_shim_acosf(float) {
}


double	cm_shim_ceil(double) {
}

double	cm_shim_sin(double) {
}

float	cm_shim_tanf(float) {
}


float	cm_shim_powf(float, float) {
}

double	cm_shim_frexp(double, int *) {
}

float	cm_shim_logf(float) {
}

double	cm_shim_floor(double) {
}

float	cm_shim_floorf(float) {
}

double	cm_shim_asin(double) {
}

float	cm_shim_sqrtf(float) {
}

double	cm_shim_tanh(double) {
}

double	cm_shim_tan(double) {
}

double	cm_shim_log10(double) {
}


double	cm_shim_cosh(double) {
}

float	cm_shim_atan2f(float, float) {
}


double	cm_shim_acos(double) {
}


double	cm_shim_pow(double, double) {
}

double	cm_shim_atan2(double, double) {
}

double	cm_shim_log(double) {
}

float	cm_shim_cosf(float) {
}


float	cm_shim_ceilf(float) {
}


double	cm_shim_exp(double) {
}

double	cm_shim_rint(double) {
}

float	cm_shim_expf(float) {
}

float	cm_shim_log10f(float) {
}

double	cm_shim_sinh(double) {
}

double	cm_shim_atan(double) {
}

float	cm_shim_sinf(float) {
}

float	cm_shim_asinf(float) {
}

double	cm_shim_fmod(double, double) {
}

double	cm_shim_sqrt(double) {
}

double	cm_shim_cos(double) {
}

volatile int* cm_shim___errno(void) {
}

long cm_shim_lrand48(void){
}

long long cm_shim_atoll(const char*) {
}


long cm_shim_strtol(const char *, char **, int){
}


int cm_shim_atoi(const char*) {
}


 void cm_shim_abort(void){
}


void cm_shim_qsort(void *, size_t, size_t, cm_shim_int(*)(const void *, const void *)){
}


char* cm_shim_getenv(const char*){
}

 void cm_shim_exit(int){
}

void cm_shim_srand48(long){
}

unsigned long cm_shim_strtoul(const char *, char **, int){
}


double cm_shim_strtod(const char*, char**)  {
}

void*  cm_shim_memset(void *, int, size_t){
}

char*  cm_shim_strcpy(char* , const char* ){
}

void*  cm_shim_memchr(const void *, int, size_t) {
}

void*  cm_shim_memmove(void *, const void *, size_t){
}

int    cm_shim_strcmp(const char *, const char *) {
}


char*  cm_shim_strrchr(const char *, int) {
}

char*  cm_shim_strncpy(char* , const char* , size_t){
}

void*  cm_shim_memcpy(void* , const void* , size_t){
}

int    cm_shim_memcmp(const void *, const void *, size_t) {
}

int    cm_shim_strncmp(const char *, const char *, size_t) {
}

char*  cm_shim_strpbrk(const char *, const char *) {
}

char*  cm_shim_strcat(char* , const char* ){
}


char*  cm_shim_strstr(const char *, const char *) {
}


char*  cm_shim_strchr(const char *, int) {
}


size_t cm_shim_strnlen(const char *, size_t) {
}


int    cm_shim_strcoll(const char *, const char *) {
}


size_t cm_shim_strlen(const char *) {
}


size_t cm_shim_strcspn(const char *, const char *) {
}

char*  cm_shim_strncat(char* , const char* , size_t){
}


char*  cm_shim_strerror(int){
}

struct hostent	*cm_shim_gethostbyname(const char *){
}

int cm_shim_getnameinfo(const struct sockaddr *, socklen_t, char *, size_t, char *, size_t, int){
}

int          cm_shim_dlclose(void*  handle){
}

void*        cm_shim_dlsym(void*  handle, const char*  symbol){
}


void*        cm_shim_dlopen(const char*  filename, int flag){
}

int cm_shim_fcntl(int, int, ...){
}

int cm_shim_open(const char*, int, ...){
}

int cm_shim_ftruncate(int, off_t){
}


int cm_shim_close(int){
}

int cm_shim_rmdir(const char *){
}

ssize_t cm_shim_pwrite(int, const void *, size_t, off_t){
}

int cm_shim_usleep(useconds_t){
}

int cm_shim_pipe(int *){
}

ssize_t cm_shim_write(int, const void *, size_t){
}

ssize_t cm_shim_pread(int, void *, size_t, off_t){
}


int cm_shim_dup(int){
}


ssize_t cm_shim_read(int, void *, size_t){
}

char *cm_shim_getcwd(char *, size_t){
}

pid_t  cm_shim_getpid(void){
}

int cm_shim_unlink(const char*){
}




void* cm_shim_malloc(size_t byte_count){
}

void* cm_shim_realloc(void* p, size_t byte_count){
}

void cm_shim_free(void* p){
}

int cm_shim_sched_yield(void){
}

void    cm_shim_longjmp(jmp_buf, int){
}


int     cm_shim_setjmp(jmp_buf){
}



FILE	*cm_shim_fdopen(int, const char *){
}

int	 cm_shim_getc(FILE *){
}

long	 cm_shim_ftell(FILE *){
}

size_t	 cm_shim_fwrite(const void * , size_t, size_t, FILE * ){
}

int	 cm_shim_fputs(const char * , FILE * ){
}

int	 cm_shim_ungetc(int, FILE *){
}

int	 cm_shim_fprintf(FILE *  , const char * , ...){
}

FILE	*cm_shim_freopen(const char * , const char * ,
	    FILE * ){
}

int	 cm_shim_fflush(FILE *){
}

int cm_shim_sprintf(char* , const char* , ...)
    {
}

int	 cm_shim_fclose(FILE *){
}

int	 cm_shim_sscanf(const char * , const char * , ...)
		{
}

int	 cm_shim_setvbuf(FILE * , char * , int, size_t){
}

FILE	*cm_shim_fopen(const char *  , const char * ){
}

int	 cm_shim_fputc(int, FILE *){
}

int	 cm_shim_fscanf(FILE * , const char * , ...)
		{
}

int	 cm_shim_remove(const char *){
}




void	 cm_shim_clearerr(FILE *){
}

size_t	 cm_shim_fread(void * , size_t, size_t, FILE * ){
}

char* cm_shim_tmpnam(char*){
}


int cm_shim_rename(const char*, const char*){
}

int	 cm_shim_printf(const char * , ...)
		{
}

int	 cm_shim_snprintf(char * , size_t, const char * , ...)
		{
}

char	*cm_shim_fgets(char * , int, FILE * ){
}

int	 cm_shim_putchar(int){
}

FILE	*cm_shim_tmpfile(void){
}

int	 cm_shim_putc(int, FILE *){
}

int	 cm_shim_fseek(FILE *, long, int){
}

 void  cm_shim_glDetachShader(GLuint program, GLuint shader){
}

 void  cm_shim_glDisable(GLenum cap){
}

 void  cm_shim_glDeleteShader(GLuint shader){
}

 void  cm_shim_glCompileShader(GLuint shader){
}

 void  cm_shim_glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void *data){
}

 void  cm_shim_glEnable(GLenum cap){
}

 void  cm_shim_glEnableVertexAttribArray(GLuint index){
}

 void  cm_shim_glBufferData(GLenum target, GLsizeiptr size, const void *data, GLenum usage){
}

 void  cm_shim_glUniform1i(GLint location, GLint v0){
}

 void  cm_shim_glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels){
}

 void  cm_shim_glAttachShader(GLuint program, GLuint shader){
}

 void  cm_shim_glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level){
}

 GLint  cm_shim_glGetAttribLocation(GLuint program, const GLchar *name){
}

 GLuint  cm_shim_glCreateProgram(void){
}

 GLboolean  cm_shim_glIsEnabled(GLenum cap){
}

 void  cm_shim_glBindTexture(GLenum target, GLuint texture){
}

 void  cm_shim_glUniform4fv(GLint location, GLsizei count, const GLfloat *value){
}

 void  cm_shim_glLinkProgram(GLuint program){
}

 void  cm_shim_glGenFramebuffers(GLsizei n, GLuint *framebuffers){
}

 void  cm_shim_glUseProgram(GLuint program){
}

 void  cm_shim_glTexParameteri(GLenum target, GLenum pname, GLint param){
}

 void  cm_shim_glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3){
}

 GLint  cm_shim_glGetUniformLocation(GLuint program, const GLchar *name){
}

 void  cm_shim_glUniform1f(GLint location, GLfloat v0){
}

 void  cm_shim_glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer){
}

 void  cm_shim_glActiveTexture(GLenum texture){
}

 void  cm_shim_glBlendFunc(GLenum sfactor, GLenum dfactor){
}

 void  cm_shim_glTexParameterf(GLenum target, GLenum pname, GLfloat param){
}

 void  cm_shim_glGetIntegerv(GLenum pname, GLint *data){
}

 void  cm_shim_glShaderSource(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length){
}

 void  cm_shim_glGenRenderbuffers(GLsizei n, GLuint *renderbuffers){
}

 void  cm_shim_glDeleteTextures(GLsizei n, const GLuint *textures){
}

 void  cm_shim_glUniform3fv(GLint location, GLsizei count, const GLfloat *value){
}

 void  cm_shim_glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer){
}

 void  cm_shim_glPixelStorei(GLenum pname, GLint param){
}

 void  cm_shim_glBindFramebuffer(GLenum target, GLuint framebuffer){
}

 void  cm_shim_glDepthMask(GLboolean flag){
}

 void  cm_shim_glPolygonOffset(GLfloat factor, GLfloat units){
}

 void  cm_shim_glCullFace(GLenum mode){
}

 void  cm_shim_glLineWidth(GLfloat width){
}

 void  cm_shim_glClear(GLbitfield mask){
}

 void  cm_shim_glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha){
}

 void  cm_shim_glGenTextures(GLsizei n, GLuint *textures){
}

 void  cm_shim_glGetShaderiv(GLuint shader, GLenum pname, GLint *params){
}

 void  cm_shim_glStencilFunc(GLenum func, GLint ref, GLuint mask){
}

 void  cm_shim_glStencilOp(GLenum fail, GLenum zfail, GLenum zpass){
}

 void  cm_shim_glGenBuffers(GLsizei n, GLuint *buffers){
}

 void  cm_shim_glBindRenderbuffer(GLenum target, GLuint renderbuffer){
}

 void  cm_shim_glScissor(GLint x, GLint y, GLsizei width, GLsizei height){
}

 void  cm_shim_glBindBuffer(GLenum target, GLuint buffer){
}

 void  cm_shim_glDrawArrays(GLenum mode, GLint first, GLsizei count){
}

 GLuint  cm_shim_glCreateShader(GLenum type){
}

 void  cm_shim_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices){
}

 void  cm_shim_glDisableVertexAttribArray(GLuint index){
}

 void  cm_shim_glUniform2fv(GLint location, GLsizei count, const GLfloat *value){
}

 void  cm_shim_glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value){
}

 void  cm_shim_glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels){
}

 void  cm_shim_glRenderbufferStorage(GLenum target, GLenum internalformat, GLsizei width, GLsizei height){
}

 void  cm_shim_glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog){
}

 void  cm_shim_glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha){
}

 GLenum  cm_shim_glCheckFramebufferStatus(GLenum target){
}

 void  cm_shim_glCompressedTexImage2D(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void *data){
}

 const GLubyte * cm_shim_glGetString(GLenum name){
}

 void  cm_shim_glDeleteProgram(GLuint program){
}

 void  cm_shim_glDeleteBuffers(GLsizei n, const GLuint *buffers){
}

 GLenum  cm_shim_glGetError(void){
}

 void  cm_shim_glViewport(GLint x, GLint y, GLsizei width, GLsizei height){
}


AConfiguration* cm_shim_AConfiguration_new(){
}



void cm_shim_AConfiguration_delete(AConfiguration* config){
}



void cm_shim_AConfiguration_fromAssetManager(AConfiguration* out, AAssetManager* am){
}



void cm_shim_AConfiguration_getCountry(AConfiguration* config, char* outCountry){
}



void cm_shim_AConfiguration_getLanguage(AConfiguration* config, char* outLanguage){
}



void cm_shim_AInputQueue_detachLooper(AInputQueue* queue){
}



float cm_shim_AMotionEvent_getY(const AInputEvent* motion_event, size_t pointer_index) {
}





int32_t cm_shim_AKeyEvent_getAction(const AInputEvent* key_event){
}



int32_t cm_shim_AInputEvent_getSource(const AInputEvent* event){
}



void cm_shim_AInputQueue_finishEvent(AInputQueue* queue, AInputEvent* event, int handled){
}



void cm_shim_AInputQueue_attachLooper(AInputQueue* queue, ALooper* looper,
        int ident, ALooper_callbackFunc callback, void* data){
}



int32_t cm_shim_AInputQueue_getEvent(AInputQueue* queue, AInputEvent** outEvent){
}



int32_t cm_shim_AKeyEvent_getKeyCode(const AInputEvent* key_event){
}





int32_t cm_shim_AMotionEvent_getAction(const AInputEvent* motion_event){
}



int32_t cm_shim_AInputQueue_preDispatchEvent(AInputQueue* queue, AInputEvent* event){
}



int32_t cm_shim_AMotionEvent_getPointerId(const AInputEvent* motion_event, size_t pointer_index){
}








int32_t cm_shim_AInputEvent_getType(const AInputEvent* event){
}



float cm_shim_AMotionEvent_getX(const AInputEvent* motion_event, size_t pointer_index) {
}



size_t cm_shim_AMotionEvent_getPointerCount(const AInputEvent* motion_event){
}



int32_t cm_shim_ANativeWindow_setBuffersGeometry(ANativeWindow* window,
        int32_t width, int32_t height, int32_t format){
}



void cm_shim_AAsset_close(AAsset* asset){
}



int cm_shim_AAsset_openFileDescriptor(AAsset* asset, off_t* outStart, off_t* outLength){
}



AAsset* cm_shim_AAssetManager_open(AAssetManager* mgr, const char* filename, int mode){
}



ALooper* cm_shim_ALooper_prepare(int opts){
}



int cm_shim_ALooper_addFd(ALooper* looper, int fd, int ident, int events,
        ALooper_callbackFunc callback, void* data){
}



int cm_shim_ALooper_pollAll(int timeoutMillis, int* outFd, int* outEvents, void** outData){
}



int cm_shim___android_log_print(int prio, const char *tag,  const char *fmt, ...){
}



SL_API SLresult SLAPI cm_shim_slCreateEngine(
	SLObjectItf             *pEngine,
	SLuint32                numOptions,
	const SLEngineOption    *pEngineOptions,
	SLuint32                numInterfaces,
	const SLInterfaceID     *pInterfaceIds,
	const SLboolean         * pInterfaceRequired
){
}


int cm_shim_select(int, fd_set*, fd_set*, fd_set*, struct timeval*){
}




int cm_shim_gettimeofday(struct timeval *, struct timezone *){
}

int cm_shim_lstat(const char*, struct stat*){
}


int cm_shim_fstat(int, struct stat*){
}

int cm_shim_mkdir(const char*, mode_t){
}

int cm_shim_stat(const char*, struct stat*){
}

 ssize_t cm_shim_recvfrom(int, void*, size_t, int, const struct sockaddr*, socklen_t*){
}

 int cm_shim_shutdown(int, int){
}

 int cm_shim_connect(int, const struct sockaddr*, socklen_t){
}

 int cm_shim_socket(int, int, int){
}

 int cm_shim_bind(int, const struct sockaddr*, int){
}

 int cm_shim_setsockopt(int, int, int, const void*, socklen_t){
}


 int cm_shim_accept(int, struct sockaddr*, socklen_t*){
}

 int cm_shim_getsockname(int, struct sockaddr*, socklen_t*){
}


 ssize_t cm_shim_sendto(int, const void*, size_t, int, const struct sockaddr*, socklen_t){
}

 int cm_shim_listen(int, int){
}


ssize_t cm_shim_send(int, const void*, size_t, int){
}


void* cm_shim_mmap(void*, size_t, int, int, int, off_t){
}

int cm_shim_munmap(void*, size_t){
}

 EGLBoolean  cm_shim_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface){
}



 __eglMustCastToProperFunctionPointerType 
       cm_shim_eglGetProcAddress(const char *procname){
}

 EGLBoolean  cm_shim_eglQuerySurface(EGLDisplay dpy, EGLSurface surface,
			   EGLint attribute, EGLint *value){
}


 EGLDisplay  cm_shim_eglGetDisplay(EGLNativeDisplayType display_id){
}


 EGLContext  cm_shim_eglGetCurrentContext(void){
}


 EGLBoolean  cm_shim_eglGetConfigs(EGLDisplay dpy, EGLConfig *configs,
			 EGLint config_size, EGLint *num_config){
}

 EGLBoolean  cm_shim_eglChooseConfig(EGLDisplay dpy, const EGLint *attrib_list,
			   EGLConfig *configs, EGLint config_size,
			   EGLint *num_config){
}

 EGLBoolean  cm_shim_eglMakeCurrent(EGLDisplay dpy, EGLSurface draw,
			  EGLSurface read, EGLContext ctx){
}


 const char *  cm_shim_eglQueryString(EGLDisplay dpy, EGLint name){
}


 EGLSurface  cm_shim_eglCreateWindowSurface(EGLDisplay dpy, EGLConfig config,
				  EGLNativeWindowType win,
				  const EGLint *attrib_list){
}



 EGLContext  cm_shim_eglCreateContext(EGLDisplay dpy, EGLConfig config,
			    EGLContext share_context,
			    const EGLint *attrib_list){
}

 EGLBoolean  cm_shim_eglInitialize(EGLDisplay dpy, EGLint *major, EGLint *minor){
}



 EGLBoolean  cm_shim_eglSwapInterval(EGLDisplay dpy, EGLint interval){
}

 EGLBoolean  cm_shim_eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config,
			      EGLint attribute, EGLint *value){
}

 EGLBoolean  cm_shim_eglDestroySurface(EGLDisplay dpy, EGLSurface surface){
}

// Still needed: {'_tolower_tab_', '_toupper_tab_', '_ctype_', '__stack_chk_guard', 'SL_IID_BUFFERQUEUE', 'SL_IID_ENGINE', '__sF', 'SL_IID_PLAY', '__cxa_atexit', '__cxa_finalize', '__stack_chk_fail'} (11 of 301)
