#include <stdio.h>
#include <yiploader.h>
#include <stdbool.h>
#include <string.h>

#include "android/android.h"
#include "asset_manager.h"

#define MA_NO_CUSTOM
#define MA_NO_DECODING
#define MA_NO_ENCODING
#define MA_NO_ENGINE
#define MA_NO_GENERATION
#define MINIAUDIO_IMPLEMENTATION
#include "vendor/miniaudio.h"

#define AUDIO_FORMAT ma_format_s16
#define AUDIO_NUM_CHANNELS 2
#define AUDIO_SAMPLE_RATE 44100

#include "QiString.h"

const char *cm_detours[] = {
	"_Z8javaInitP11android_app",
	"_Z11javaCommandRK8QiString",
	"_Z15computeChecksumRK8QiStringPc",
	"_Znwj7MemType",
	"_ZN19QiAudioDeviceOpenSl10setEnabledEb",
	"_ZN23QiAudioDeviceOpenSlImpl6attachEP7QiAudio",
	"_ZN6Player7decryptEPci",
	"_ZN6Player7encryptEPci",
	NULL,
};

const char *cm_pointers[] = {
	"_ZN7QiAudio10fillBufferEPsi",
	NULL,
};

ANDROID_ABI void (*_ZN7QiAudio10fillBufferEPsi)(void *audio, short *buffer, size_t size) ANDROID_ABI;

ANDROID_ABI int _Z8javaInitP11android_app(struct android_app *self) {
	return 1;
}

ANDROID_ABI QiString _Z11javaCommandRK8QiString(QiString *command) {
	// fprintf(stderr, "[CM] javaCommand(%s)\n", command->data ? command->data : command->cache);
	QiString string;
	string.data = NULL;
	string.capacity = 0x20;
	string.length = 0;
	string.cache[0] = '\0';
	return string;
}

ANDROID_ABI void _Z15computeChecksumRK8QiStringPc(QiString *apk_path, char *buffer) {
	CMAsset *asset = CMAssetManager_open(gAssetManager, "sig.mp3", AASSET_MODE_UNKNOWN);
	
	if (!asset) {
		return;
	}
	
	int fd = CMAsset_openFileDescriptor(asset, NULL, NULL);
	
	if (fd < 0) {
		return;
	}
	
	read(fd, buffer, 256);
	close(fd);
	CMAsset_close(asset);
}

ANDROID_ABI void *_Znwj7MemType(size_t size, int memtype) {
	// fprintf(stderr, "[CM] operator.new(0x%zx)\n", size);
	return malloc(size);
}

typedef struct MinAudioImpl {
	void *audio;
	void *mutex;
	ma_device_config config;
	ma_device device;
} MinAudioImpl;

_Static_assert(sizeof(MinAudioImpl) <= 0x2024, "MinAudioImpl MUST be less than 0x2024 bytes");

typedef struct QiAudioDeviceOpenSl {
	void *__vtable;
	MinAudioImpl *impl;
	void *audio;
} QiAudioDeviceOpenSl;

void cm_audio_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
	// fprintf(stderr, "cm_audio_callback()\n");
	const size_t numBytes = 2 * sizeof(short) * frameCount;
	void *audio = ((MinAudioImpl *) pDevice->pUserData)->audio;
	fprintf(stderr, "audio=%p pOutput=%p numBytes=0x%x\n", audio, pOutput, numBytes);
	_ZN7QiAudio10fillBufferEPsi(audio, pOutput, numBytes);
	// memset(pOutput, 0, numBytes);
}

void cm_audio_attach(MinAudioImpl *self, void *audio) {
	ma_result error;
	
	self->audio = audio;
	
	self->config = ma_device_config_init(ma_device_type_playback);
	self->config.playback.format = AUDIO_FORMAT;
	self->config.playback.channels = AUDIO_NUM_CHANNELS;
	self->config.sampleRate = AUDIO_SAMPLE_RATE;
	self->config.dataCallback = cm_audio_callback;
	self->config.pUserData = self;
	
	if ((error = ma_device_init(NULL, &self->config, &self->device)) != MA_SUCCESS) {
		fprintf(stderr, "[MinAudioImpl] ma_device_init() failed (error %d)\n", error);
		return;
	}
	
	if ((error = ma_device_start(&self->device)) != MA_SUCCESS) {
		fprintf(stderr, "[MinAudioImpl] ma_device_start() failed (error %d)\n", error);
		ma_device_uninit(&self->device);
	}
	
	fprintf(stderr, "[MinAudioImpl] device.playback.name=%s\n", self->device.playback.name);
}

void cm_audio_detach(MinAudioImpl *self) {
	ma_device_uninit(&self->device);
	self->audio = NULL;
}

ANDROID_ABI void _ZN19QiAudioDeviceOpenSl10setEnabledEb(QiAudioDeviceOpenSl *self, bool enable) {
	if (enable) {
		if (!self->impl->audio) {
			cm_audio_attach(self->impl, self->audio);
		}
	}
	else {
		if (self->impl->audio) {
			cm_audio_detach(self->impl);
		}
	}
}

// FIXME (maybe)
// Clearing the quick save does not encrypt the quick save due to a bug. This
// technically makes it a corrupt quick save.
// Normally, this is fine, but for us it seems to be problematic and I'm unsure
// why exactly. Maybe the xml parser is trying to throw an exception? (We don't
// support exceptions.)
// This is sort of moot anyway since I want to ship with save encryption
// disabled, I think it makes no sense for an open and moddable game to do that,
// but if it's related to an underlying bug I'd obviously like to fix that.
ANDROID_ABI void _ZN6Player7decryptEPci() {}
ANDROID_ABI void _ZN6Player7encryptEPci() {}
