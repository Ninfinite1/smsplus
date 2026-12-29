#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <libgen.h>
#include <errno.h>
#include <sys/stat.h>

#include <GLFW/glfw3.h>

#include "shared.h"

#include "video.h"
#include "audio.h"

static GLFWwindow *window;

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {

	// Gamepad 1
	if (key == GLFW_KEY_UP) {
		if (action == GLFW_PRESS) { input.pad[0] |= INPUT_UP; }
		else if (action == GLFW_RELEASE) { input.pad[0] &= ~INPUT_UP; }
	}
	
	if (key == GLFW_KEY_DOWN) {
		if (action == GLFW_PRESS) { input.pad[0] |= INPUT_DOWN; }
		else if (action == GLFW_RELEASE) { input.pad[0] &= ~INPUT_DOWN; }
	}
	
	if (key == GLFW_KEY_LEFT) {
		if (action == GLFW_PRESS) { input.pad[0] |= INPUT_LEFT; }
		else if (action == GLFW_RELEASE) { input.pad[0] &= ~INPUT_LEFT; }
	}
	
	if (key == GLFW_KEY_RIGHT) {
		if (action == GLFW_PRESS) { input.pad[0] |= INPUT_RIGHT; }
		else if (action == GLFW_RELEASE) { input.pad[0] &= ~INPUT_RIGHT; }
	}
	
	if (key == GLFW_KEY_Z) {
		if (action == GLFW_PRESS) { input.pad[0] |= INPUT_BUTTON1; }
		else if (action == GLFW_RELEASE) { input.pad[0] &= ~INPUT_BUTTON1; }
	}
	
	if (key == GLFW_KEY_A) {
		if (action == GLFW_PRESS) { input.pad[0] |= INPUT_BUTTON2; }
		else if (action == GLFW_RELEASE) { input.pad[0] &= ~INPUT_BUTTON2; }
	}
	
	// Gamepad 2
	if (key == GLFW_KEY_I) {
		if (action == GLFW_PRESS) { input.pad[1] |= INPUT_UP; }
		else if (action == GLFW_RELEASE) { input.pad[1] &= ~INPUT_UP; }
	}
	
	if (key == GLFW_KEY_K) {
		if (action == GLFW_PRESS) { input.pad[1] |= INPUT_DOWN; }
		else if (action == GLFW_RELEASE) { input.pad[1] &= ~INPUT_DOWN; }
	}
	
	if (key == GLFW_KEY_J) {
		if (action == GLFW_PRESS) { input.pad[1] |= INPUT_LEFT; }
		else if (action == GLFW_RELEASE) { input.pad[1] &= ~INPUT_LEFT; }
	}
	
	if (key == GLFW_KEY_L) {
		if (action == GLFW_PRESS) { input.pad[1] |= INPUT_RIGHT; }
		else if (action == GLFW_RELEASE) { input.pad[1] &= ~INPUT_RIGHT; }
	}
	
	if (key == GLFW_KEY_SEMICOLON) {
		if (action == GLFW_PRESS) { input.pad[1] |= INPUT_BUTTON1; }
		else if (action == GLFW_RELEASE) { input.pad[1] &= ~INPUT_BUTTON1; }
	}
	
	if (key == GLFW_KEY_APOSTROPHE) {
		if (action == GLFW_PRESS) { input.pad[1] |= INPUT_BUTTON2; }
		else if (action == GLFW_RELEASE) { input.pad[1] &= ~INPUT_BUTTON2; }
	}
}

int main (int argc, char *argv[]) {

	// Load ROM
	if(!load_rom()){
		fprintf(stderr, "Error: Failed to load");
		exit(1);
	}
	
	// Set defaults
	audio_rate = 48000;
	
	// Create video buffer and grab the pointer
	smsp_video_create_buffer();
	uint8_t *pixels = smsp_video_pixels_ptr();
	
	// Set parameters for internal bitmap
	bitmap.data = pixels;
	
	// Set parameters for internal sound
	snd.fm_which = SND_YM2413;
	snd.sample_rate = audio_rate;
	snd.mixer_callback = NULL;

	sms.use_fm = true;
	
	// Initialize all systems and power on
	system_init();
	system_reset();
	
	// Initialize GLFW
	if (!glfwInit()) { return -1; }
	
	// Set the GL version
	glfwDefaultWindowHints();
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	
	int windowwidth = 512;
	int windowheight = 384;
	
	// Create a windowed mode window and its OpenGL context
	window = glfwCreateWindow(windowwidth, windowheight, "SMS Plus", NULL, NULL);
	
	// If the window can't be created, kill the program
	if (!window) {
		glfwTerminate();
		fprintf(stderr, "Error: Failed to create window.\n");
		return -1;
	}
	
	// Set up keyboard callback function
	glfwSetKeyCallback(window, key_callback);
	
	// Make the window's context current
	glfwMakeContextCurrent(window);
	
	// Initialize OpenGL and audio output
	ogl_init();
	audio_init();
	
	// Loop until the user closes the window
	while (!glfwWindowShouldClose(window)) {
		// Push audio samples
		audio_push();
		
		// Refresh video data
		bitmap.data = pixels;
		
		// Execute frame(s)
		system_frame();
		
		// Render/Blit the Frame
		ogl_render();
		
		// Swap front and back buffers
		glfwSwapBuffers(window);
		
		// Poll for and process events
		glfwPollEvents();
	}
	
	// Deinitialize audio and video output
	ogl_deinit();
	audio_deinit();
	
	glfwTerminate();
	
	// Shut down
	system_shutdown();
	return 0;
}
