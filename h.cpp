#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <print>
#include <numbers>
#include <typeinfo>
#include <stdexcept>

#include <cstdlib>

#include <support/error.hpp>
#include <support/program.hpp>
#include <support/checkpoint.hpp>
#include <support/debug_output.hpp>

#include <vmlib/stdtypes.hpp>
#include <vmlib/transform3d.hpp>

#include "defaults.hpp"
#include "cube.hpp"

namespace
{
	constexpr char const* kWindowTitle = "COMP3812 - 3D Cube";

	constexpr float kMovementPerSecond_ = 5.f; // units per second
	constexpr float kMouseSensitivity_ = 0.01f; // radians per pixel

	struct State_
	{
		ShaderProgram* prog;

		struct CamCtrl_
		{
			bool cameraActive;
			bool actionZoomIn, actionZoomOut;
			
			float phi, theta;
			float radius;

			float lastX, lastY;
		} camControl;
	};

	void glfw_callback_error_( int, char const* );

	void glfw_callback_key_( GLFWwindow*, int, int, int, int );
	void glfw_callback_motion_( GLFWwindow*, double, double );

	struct GLFWCleanupHelper
	{
		~GLFWCleanupHelper();
	};
	struct GLFWWindowDeleter
	{
		~GLFWWindowDeleter();
		GLFWwindow* window;
	};
}

int main() try
{
	// Initialize GLFW
	if( GLFW_TRUE != glfwInit() )
	{
		char const* msg = nullptr;
		int ecode = glfwGetError( &msg );
		throw Error( "glfwInit() failed with '{}' ({})", msg, ecode );
	}

	// Ensure that we call glfwTerminate() at the end of the program.
	GLFWCleanupHelper cleanupHelper;

	// Configure GLFW and create window
	glfwSetErrorCallback( &glfw_callback_error_ );

	glfwWindowHint( GLFW_SRGB_CAPABLE, GLFW_TRUE );
	glfwWindowHint( GLFW_DOUBLEBUFFER, GLFW_TRUE );

	glfwWindowHint( GLFW_SCALE_FRAMEBUFFER, GLFW_FALSE ); // Disable content scaling for now (e.g., retina displays)

#	if !defined(__APPLE__)
	// Most platforms will support OpenGL 4.3
	glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 4 );
	glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 3 );
#	else // defined(__APPLE__)
	// Apple has at most OpenGL 4.1, so don't ask for something newer.
	glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 4 );
	glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 1 );
#	endif // ~ __APPLE__
	glfwWindowHint( GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE );
	glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );

	//TODO: additional GLFW configuration here

#	if !defined(NDEBUG)
	// When building in debug mode, request an OpenGL debug context. This
	// enables additional debugging features. However, this can carry extra
	// overheads. We therefore do not do this for release builds.
	glfwWindowHint( GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE );
#	endif // ~ !NDEBUG

	GLFWwindow* window = glfwCreateWindow(
		1280,
		720,
		kWindowTitle,
		nullptr, nullptr
	);

	if( !window )
	{
		char const* msg = nullptr;
		int ecode = glfwGetError( &msg );
		throw Error( "glfwCreateWindow() failed with '{}' ({})", msg, ecode );
	}

	GLFWWindowDeleter windowDeleter{ window };

	// Set up event handling
	State_ state{};

	glfwSetWindowUserPointer( window, &state );

	glfwSetKeyCallback( window, &glfw_callback_key_ );
	glfwSetCursorPosCallback( window, &glfw_callback_motion_ );

	// Set up drawing stuff
	glfwMakeContextCurrent( window );
	glfwSwapInterval( 1 ); // V-Sync is on.

	// Initialize GLAD
	// This will load the OpenGL API. We mustn't make any OpenGL calls before this!
	if( !gladLoadGLLoader( (GLADloadproc)&glfwGetProcAddress ) )
		throw Error( "gladLoadGLLoader() failed - cannot load GL API!" );

	std::print( "RENDERER {}\n", (char const*)glGetString( GL_RENDERER ) );
	std::print( "VENDOR {}\n", (char const*)glGetString( GL_VENDOR ) );
	std::print( "VERSION {}\n", (char const*)glGetString( GL_VERSION ) );
	std::print( "SHADING_LANGUAGE_VERSION {}\n", (char const*)glGetString( GL_SHADING_LANGUAGE_VERSION ) );

	// Debug output
#	if !defined(NDEBUG)
	setup_gl_debug_output();
#	endif // ~ !NDEBUG

	// Global GL state
	OGL_CHECKPOINT_ALWAYS();

	// TODO: global GL setup goes here

	glEnable(GL_FRAMEBUFFER_SRGB); 
	glEnable(GL_CULL_FACE);

	glClearColor(0.2f, 0.2f, 0.2f, 0.0f);


	OGL_CHECKPOINT_ALWAYS();

	// Get actual framebuffer size.
	// This can be different from the window size, as standard window
	// decorations (title bar, borders, ...) may be included in the window size
	// but not be part of the drawable surface area.
	int iwidth, iheight;
	glfwGetFramebufferSize( window, &iwidth, &iheight );

	glViewport( 0, 0, iwidth, iheight );

	// Load shader program
	ShaderProgram prog( {
		{ GL_VERTEX_SHADER, "assets/ex3/default.vert" },
		{ GL_FRAGMENT_SHADER, "assets/ex3/default.frag" }
	} );

	state.prog = &prog;
	state.camControl.radius = 10.f;

	// Animation state
	auto last = Clock::now();

	float angle = 0.f;

	// Create vertex buffers and VAO
	//TODO: create VBOs and VAO

	//k cube

	GLuint positionVBO = 0;
	glGenBuffers( 1, &positionVBO );
	glBindBuffer( GL_ARRAY_BUFFER, positionVBO );
	glBufferData( GL_ARRAY_BUFFER, sizeof(kCubePositions), kCubePositions, GL_STATIC_DRAW);

	//k cube colours


	GLuint colorVBO = 0;
	glGenBuffers( 1, &colorVBO );
	glBindBuffer( GL_ARRAY_BUFFER, colorVBO );
	glBufferData( GL_ARRAY_BUFFER, sizeof(kCubeColors), kCubeColors, GL_STATIC_DRAW);

	GLuint vao = 0;
	glGenVertexArrays( 1, &vao );
	glBindVertexArray( vao );

	glBindBuffer( GL_ARRAY_BUFFER, positionVBO );
	glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray( 0 );

	glBindBuffer( GL_ARRAY_BUFFER, colorVBO );
	glVertexAttribPointer( 1, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray( 1 );

	glBindVertexArray(0);
	glBindBuffer( GL_ARRAY_BUFFER, 0 );

	glDeleteBuffers( 1, &positionVBO );
	glDeleteBuffers( 1, &colorVBO );


	// Main loop
	while( !glfwWindowShouldClose( window ) )
	{
		// Check if window was resized.
		float fbwidth, fbheight;
		{
			int nwidth, nheight;
			glfwGetFramebufferSize( window, &nwidth, &nheight );

			fbwidth = float(nwidth);
			fbheight = float(nheight);

			if( 0 == nwidth || 0 == nheight )
			{
				// Window minimized? Pause until it is unminimized.
				// This is a bit of a hack.
				do
				{
					glfwWaitEvents();
					glfwGetFramebufferSize( window, &nwidth, &nheight );
				} while( 0 == nwidth || 0 == nheight );
			}

			glViewport( 0, 0, nwidth, nheight );
		}

		// Update state
		auto const now = Clock::now();
		float dt = std::chrono::duration_cast<Secondsf>(now-last).count();
		last = now;


		angle += dt * std::numbers::pi_v<float> * 0.3f;
		if( angle >= 2.f*std::numbers::pi_v<float> )
			angle -= 2.f*std::numbers::pi_v<float>;

		// Update camera state
		if( state.camControl.actionZoomIn )
			state.camControl.radius -= kMovementPerSecond_ * dt;
		else if( state.camControl.actionZoomOut )
			state.camControl.radius += kMovementPerSecond_ * dt;

		if( state.camControl.radius <= 0.1f )
			state.camControl.radius = 0.1f;

		// Update: compute matrices
		//TODO: define and compute projCameraWorld matrix
		Mat44f model2world = make_rotation_y(angle);

		Mat44f world2camera = make_translation({0.f, 0.f, -10.f});

		Mat44f projection = make_perspective_projection(
			60.f * std::numbers::pi_v<float> / 180.f,
			fbwidth / float (fbheight), 
			0.1f, 100.0f
		);

		Mat44f projCameraWorld = projection * world2camera * model2world;


		// Draw scene
		OGL_CHECKPOINT_DEBUG();

		//TODO: draw frame

		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram( prog.programId() );


		// static float const baseColor[] = {0.2f, 1.f, 1.f};
		// glUniform4fv( 0, 1, baseColor );

		glUniformMatrix4fv(
			0, 
			1, GL_TRUE, projCameraWorld.data()
		);

		glBindVertexArray( vao );
		glDrawArrays( GL_TRIANGLES, 0, 36 );


		OGL_CHECKPOINT_DEBUG();

		// Display results
		glfwSwapBuffers( window );

		// Let GLFW process events
		glfwPollEvents();

		glBindVertexArray(0);
		glUseProgram(0);
	}

	// Cleanup.
	state.prog = nullptr;

	//TODO: additional cleanup


	
	return 0;
}
catch( std::exception const& eErr )
{
	std::print( stderr, "Top-level Exception ({}):\n", typeid(eErr).name() );
	std::print( stderr, "{}\n", eErr.what() );
	std::print( stderr, "Bye.\n" );
	return 1;
}


namespace
{
	void glfw_callback_error_( int aErrNum, char const* aErrDesc )
	{
		std::print( stderr, "GLFW error: {} ({})\n", aErrDesc, aErrNum );
	}

	void glfw_callback_key_( GLFWwindow* aWindow, int aKey, int, int aAction, int )
	{
		if( GLFW_KEY_ESCAPE == aKey && GLFW_PRESS == aAction )
		{
			glfwSetWindowShouldClose( aWindow, GLFW_TRUE );
			return;
		}

		if( auto* state = static_cast<State_*>(glfwGetWindowUserPointer( aWindow )) )
		{
			// R-key reloads shaders.
			if( GLFW_KEY_R == aKey && GLFW_PRESS == aAction )
			{
				if( state->prog )
				{
					try
					{
						state->prog->reload();
						std::print( stderr, "Shaders reloaded and recompiled.\n" );
					}
					catch( std::exception const& eErr )
					{
						std::print( stderr, "Error when reloading shader:\n" );
						std::print( stderr, "{}\n", eErr.what() );
						std::print( stderr, "Keeping old shader.\n" );
					}
				}
			}

			// Space toggles camera
			if( GLFW_KEY_SPACE == aKey && GLFW_PRESS == aAction )
			{
				state->camControl.cameraActive = !state->camControl.cameraActive;

				if( state->camControl.cameraActive )
					glfwSetInputMode( aWindow, GLFW_CURSOR, GLFW_CURSOR_HIDDEN );
				else
					glfwSetInputMode( aWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL );
			}

			// Camera controls if camera is active
			if( state->camControl.cameraActive )
			{
				if( GLFW_KEY_W == aKey )
				{
					if( GLFW_PRESS == aAction )
						state->camControl.actionZoomIn = true;
					else if( GLFW_RELEASE == aAction )
						state->camControl.actionZoomIn = false;
				}
				else if( GLFW_KEY_S == aKey )
				{
					if( GLFW_PRESS == aAction )
						state->camControl.actionZoomOut = true;
					else if( GLFW_RELEASE == aAction )
						state->camControl.actionZoomOut = false;
				}
			}
		}
	}

	void glfw_callback_motion_( GLFWwindow* aWindow, double aX, double aY )
	{
		if( auto* state = static_cast<State_*>(glfwGetWindowUserPointer( aWindow )) )
		{
			if( state->camControl.cameraActive )
			{
				auto const dx = float(aX-state->camControl.lastX);
				auto const dy = float(aY-state->camControl.lastY);

				state->camControl.phi += dx*kMouseSensitivity_;
				
				state->camControl.theta += dy*kMouseSensitivity_;
				if( state->camControl.theta > std::numbers::pi_v<float>/2.f )
					state->camControl.theta = std::numbers::pi_v<float>/2.f;
				else if( state->camControl.theta < -std::numbers::pi_v<float>/2.f )
					state->camControl.theta = -std::numbers::pi_v<float>/2.f;
			}

			state->camControl.lastX = float(aX);
			state->camControl.lastY = float(aY);
		}
	}
}

namespace
{
	GLFWCleanupHelper::~GLFWCleanupHelper()
	{
		glfwTerminate();
	}

	GLFWWindowDeleter::~GLFWWindowDeleter()
	{
		if( window )
			glfwDestroyWindow( window );
	}
}


#version 430

in vec3 v2fColor;


layout (location = 0) out vec3 oColor;

void main()
{ 
    oColor = v2fColor;
}


#version 430

layout(location = 0) in vec3 iPosition;
layout (location = 1) in vec3 iColor;

layout (location = 0) uniform mat4 uProjCameraWorld;


out vec3 v2fColor;

void main()
{
    v2fColor = iColor;

    gl_Position = uProjCameraWorld * vec4(iPosition, 1.0);

}


#ifndef TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68
#define TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68

// SOLUTION_TAGS: gl-(ex-[3456]|cw-3)

#include "stdtypes.hpp"

// Note: for simplicity, we define these only for 4x4 float matrices.

inline
Mat44f make_rotation_x( float aAngle ) noexcept
{
	Mat44f ret{};

	ret[0, 0] = 1.f;
	ret[0, 1] = 0.f;
	ret[0, 2] = 0.f;
	ret[1, 0] = 0.f;
	ret[1, 1] = cos(aAngle);
	ret[1, 2] = -sin(aAngle);
	ret[2, 0] = 0.f;
	ret[2, 1] = sin(aAngle);
	ret[2, 2] = cos(aAngle);

	return ret; // TODO: implement me
}


inline
Mat44f make_rotation_y( float aAngle ) noexcept
{

	Mat44f ret{};

	ret[0, 0] = cos(aAngle);
	ret[0, 1] = 0.f;
	ret[0, 2] = sin(aAngle);
	ret[1, 0] = 0.f;
	ret[1, 1] = 1.f;
	ret[1, 2] = 0.f;
	ret[2, 0] = -sin(aAngle);
	ret[2, 1] = 0.f;
	ret[2, 2] = cos(aAngle);


	return ret; // TODO: implement me
}

inline
Mat44f make_rotation_z( float aAngle ) noexcept
{
	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0;
			
		}
	}

	ret[0, 0] = cos(aAngle);
	ret[0, 1] = -sin(aAngle);
	ret[0, 2] =0.f;
	ret[1, 0] = sin(aAngle);
	ret[1, 1] = cos(aAngle);
	ret[1, 2] = 0.f;
	ret[2, 0] = 0.f;
	ret[2, 1] = 0.f;
	ret[2, 2] = 1.f;

	return ret; // TODO: implement me
}

inline
Mat44f make_translation( Vec3f aTranslation ) noexcept
{

	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			if (i == j) {
				ret[i, j] = 1;
			}
			else {
				ret[i, j] = 0;
			}
			
		}
	}

	ret[0, 3] = aTranslation[0];
	ret[1, 3] = aTranslation[1];
	ret[2, 3] = aTranslation[2];


	return ret; // TODO: implement me
}
inline
Mat44f make_scaling( float aSX, float aSY, float aSZ ) noexcept
{

	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0.f;
			
		}
	}
	ret[0, 0] = aSX;
	ret[1, 1] = aSY;
	ret[2, 2] = aSZ;

	return ret; // TODO: implement me
}

inline
Mat44f make_perspective_projection( float aFovInRadians, float aAspect, float aNear, float aFar ) noexcept
{
	Mat44f ret{};
	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0.f;
			
			
		}
	}

	float const v = tan(aFovInRadians * 0.5f);
	float const sy = 1.f / (v * aAspect);
	float const sx = sy / aAspect;
	float const a = -(aFar + aNear) / (aFar - aNear);
	float const b = 2.f * aFar * aNear / (aFar - aNear); 

	ret[0, 0] = sx;
	ret[1, 1] = sy;
	ret[2, 2] = a;
	ret[2, 3] = b;
	ret[3, 2] = -1.f;
	ret[3, 3] = 0.f;

	return ret; // TODO: implement me
}

inline
Mat33f mat44_to_mat33( Mat44f const& aM )
{
	return {}; // TODO: implement me
}

#endif // TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68
#ifndef TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68
#define TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68

// SOLUTION_TAGS: gl-(ex-[3456]|cw-3)

#include "stdtypes.hpp"

// Note: for simplicity, we define these only for 4x4 float matrices.

inline
Mat44f make_rotation_x( float aAngle ) noexcept
{
	Mat44f ret{};

	ret[0, 0] = 1.f;
	ret[0, 1] = 0.f;
	ret[0, 2] = 0.f;
	ret[1, 0] = 0.f;
	ret[1, 1] = cos(aAngle);
	ret[1, 2] = -sin(aAngle);
	ret[2, 0] = 0.f;
	ret[2, 1] = sin(aAngle);
	ret[2, 2] = cos(aAngle);
	ret[3, 3] = 1.0f;

	return ret; // TODO: implement me
}


inline
Mat44f make_rotation_y( float aAngle ) noexcept
{

	Mat44f ret{};

	ret[0, 0] = cos(aAngle);
	ret[0, 1] = 0.f;
	ret[0, 2] = sin(aAngle);
	ret[1, 0] = 0.f;
	ret[1, 1] = 1.f;
	ret[1, 2] = 0.f;
	ret[2, 0] = -sin(aAngle);
	ret[2, 1] = 0.f;
	ret[2, 2] = cos(aAngle);
	ret[3, 3] = 1.0f;


	return ret; // TODO: implement me
}

inline
Mat44f make_rotation_z( float aAngle ) noexcept
{
	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0;
			
		}
	}

	ret[0, 0] = cos(aAngle);
	ret[0, 1] = -sin(aAngle);
	ret[0, 2] =0.f;
	ret[1, 0] = sin(aAngle);
	ret[1, 1] = cos(aAngle);
	ret[1, 2] = 0.f;
	ret[2, 0] = 0.f;
	ret[2, 1] = 0.f;
	ret[2, 2] = 1.f;
	ret[3, 3] = 1.0f;

	return ret; // TODO: implement me
}

inline
Mat44f make_translation( Vec3f aTranslation ) noexcept
{

	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			if (i == j) {
				ret[i, j] = 1;
			}
			else {
				ret[i, j] = 0;
			}
			
		}
	}

	ret[0, 3] = aTranslation[0];
	ret[1, 3] = aTranslation[1];
	ret[2, 3] = aTranslation[2];


	return ret; // TODO: implement me
}
inline
Mat44f make_scaling( float aSX, float aSY, float aSZ ) noexcept
{

	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0.f;
			
		}
	}
	ret[0, 0] = aSX;
	ret[1, 1] = aSY;
	ret[2, 2] = aSZ;

	return ret; // TODO: implement me
}

inline
Mat44f make_perspective_projection( float aFovInRadians, float aAspect, float aNear, float aFar ) noexcept
{
	Mat44f ret{};
	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0.f;
			
			
		}
	}

	float const s = 1.0f / tan(aFovInRadians * 0.5f);
	float const sy = s;
	float const sx = s / aAspect;
	float const a = -(aFar + aNear) / (aFar - aNear);
	float const b = -2.f * aFar * aNear / (aFar - aNear); 

	ret[0, 0] = sx;
	ret[1, 1] = sy;
	ret[2, 2] = a;
	ret[2, 3] = b;
	ret[3, 2] = -1.f;
	ret[3, 3] = 0.f;

	return ret; // TODO: implement me
}

inline
Mat33f mat44_to_mat33( Mat44f const& aM )
{
	Mat33f ret{};

	for (std::size_t i=0; i <3; i++) {
		for (std::size_t j = 0; j <3; j++) {

			ret[i, j] = aM[i, j];


		}
	}
	return ret; // TODO: implement me
}

#endif // TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68
