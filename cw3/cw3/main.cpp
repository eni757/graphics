#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <print>
#include <numbers>
#include <typeinfo>
#include <stdexcept>
#include <stb_image.h>

#include <cstdlib>

#include <support/error.hpp>
#include <support/program.hpp>
#include <support/checkpoint.hpp>
#include <support/debug_output.hpp>

#include <rapidobj/rapidobj.hpp>

#include <vmlib/stdtypes.hpp>
#include <vmlib/transform3d.hpp>

#include "defaults.hpp"
#include "input.hpp"
#include "camera.hpp"
#include "runconfig.hpp"


namespace
{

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
struct SimpleMeshData
{
	std::vector<Vec3f> positions{}; 
	std::vector<Vec3f> normals{}; 
	std::vector<Vec3f> colors{};
	std::vector<Vec2f> texcoords;
	GLuint vao;
	GLuint texture;
	unsigned int vertexCount;
	
};

struct Item {
	unsigned int numOfMaterials;
	std::vector<SimpleMeshData> mesh{};
	rapidobj::Result object;
	
};
//creating a vao function, since we will be making multiple instances
GLuint create_vao(SimpleMeshData const& aMeshData) {

	GLuint positionVBO = 0;
	glGenBuffers(1, &positionVBO);
	glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
	glBufferData(GL_ARRAY_BUFFER, aMeshData.positions.size() * sizeof(Vec3f), aMeshData.positions.data(), GL_STATIC_DRAW);

	GLuint colorVBO = 0;
	glGenBuffers(1, &colorVBO);
	glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
	glBufferData(GL_ARRAY_BUFFER, aMeshData.colors.size() * sizeof(Vec3f), aMeshData.colors.data(), GL_STATIC_DRAW);

	GLuint normalVBO = 0;
	glGenBuffers(1, &normalVBO);
	glBindBuffer(GL_ARRAY_BUFFER, normalVBO);
	glBufferData(GL_ARRAY_BUFFER, aMeshData.normals.size() * sizeof(Vec3f), aMeshData.normals.data(), GL_STATIC_DRAW);

	GLuint textureVBO = 0;
	glGenBuffers( 1, &textureVBO );
	glBindBuffer( GL_ARRAY_BUFFER, textureVBO );
	glBufferData(GL_ARRAY_BUFFER, aMeshData.texcoords.size() * sizeof(Vec2f), aMeshData.texcoords.data(), GL_STATIC_DRAW);
	

	GLuint vao = 0;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glBindBuffer(GL_ARRAY_BUFFER, positionVBO);
	glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray( 0 );

	glBindBuffer( GL_ARRAY_BUFFER, colorVBO );
	glVertexAttribPointer( 1, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray( 1 );

	glBindBuffer( GL_ARRAY_BUFFER, normalVBO );
	glVertexAttribPointer( 2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray( 2 );

	glBindBuffer(GL_ARRAY_BUFFER, textureVBO);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
	glEnableVertexAttribArray(3);

	glBindVertexArray(0);
	glBindBuffer( GL_ARRAY_BUFFER, 0 );

	glDeleteBuffers( 1, &positionVBO );
	glDeleteBuffers( 1, &colorVBO );
	glDeleteBuffers(1, &normalVBO);
	glDeleteBuffers(1, &textureVBO);

	return vao;
}


//make a function for textures too
GLuint load_texture_2D (char const* aPath) {
	assert( aPath );
	stbi_set_flip_vertically_on_load(true);
	int w, h, channels;

	//generate textures
	GLuint tex = 0;
	
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);

	// if(aPath[0] == '\0') { //if empty then return a white pixel i think. 
	// 	unsigned char white[4] = {255, 255, 255, 255};
	// 	glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8_ALPHA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
	// 	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	// 	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	// 	return tex;
	// }
	stbi_uc* ptr = stbi_load(aPath, &w, &h, &channels, 4);
	if (!ptr)
		throw Error("Unable to load image '{}'", aPath);
	

	glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8_ALPHA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, ptr);

	stbi_image_free(ptr);

	glGenerateMipmap(GL_TEXTURE_2D);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY, 6.f);

	return tex;

}

Item create_item(char const* aPath) {
	Item item;

	item.object = rapidobj::ParseFile(aPath);
// 	if (item.object.error) {
//     std::print("rapidobj error: {}\n", item.object.error.code.message());
// }

	// rapidobj::Material fallbackMat{};
	// fallbackMat.ambient = {0.2f, 0.2f, 0.2f};
	// fallbackMat.diffuse = {0.8f, 0.8f, 0.8f};
	// item.object.materials.push_back(fallbackMat);
	
	
	rapidobj::Triangulate(item.object);
	item.numOfMaterials = item.object.materials.size();
	item.mesh.resize(item.numOfMaterials);
	std::filesystem::path baseDir = std::filesystem::path(aPath).parent_path();
	
	for(auto const& shape: item.object.shapes) {

		//create as many meshes as needed

		for(std::size_t i =0; i < shape.mesh.indices.size(); i++) {
			auto const& idx =shape.mesh.indices[i];
			auto current_material = shape.mesh.material_ids[i/3];
			//if (current_material < 0) {current_material = item.numOfMaterials-1;} //error handling stuff
			auto const& mat = item.object.materials[current_material];

			//std::print("material: {}, i: {}\n", current_material, i);

			item.mesh[current_material].positions.emplace_back(
				Vec3f{item.object.attributes.positions[idx.position_index*3+0],
				item.object.attributes.positions[idx.position_index*3+1],
				item.object.attributes.positions[idx.position_index*3+2]
				});
			
			if(idx.normal_index >= 0) {
				item.mesh[current_material].normals.emplace_back(Vec3f {
					item.object.attributes.normals[idx.normal_index*3+0],
					item.object.attributes.normals[idx.normal_index*3+1],
					item.object.attributes.normals[idx.normal_index*3+2]
				});
			} else {
				item.mesh[current_material].normals.emplace_back(Vec3f(0.f, 1.f, 0.f));
			}


			item.mesh[current_material].colors.emplace_back(Vec3f{
				mat.ambient[0], 
				mat.ambient[1], 
				mat.ambient[2]
			});
			
			if (idx.texcoord_index >=0) {
				item.mesh[current_material].texcoords.emplace_back(Vec2f {
					item.object.attributes.texcoords[idx.texcoord_index*2+0], 
					item.object.attributes.texcoords[idx.texcoord_index*2+1],
					
				});
			}else {
				item.mesh[current_material].texcoords.emplace_back(Vec2f{0.f, 0.f});
			}
		}
	
	}
	for (std::size_t i = 0; i < item.numOfMaterials; i++) {
		item.mesh[i].vertexCount = item.mesh[i].positions.size();
		if (item.mesh[i].vertexCount == 0) {continue;}
		item.mesh[i].vao = create_vao(item.mesh[i]);

		auto const& texName = item.object.materials[i].diffuse_texname;
		if (texName.empty()) {
    		item.mesh[i].texture = load_texture_2D(""); // returns 1x1 white texture
		} else {
			std::filesystem::path fullTexPath = baseDir / texName;
			item.mesh[i].texture = load_texture_2D(fullTexPath.string().c_str());
		}
		
	}
	std::print("Loaded OBJ '{}': {} materials, {} shapes\n", aPath, item.numOfMaterials, item.object.shapes.size());
	for (std::size_t i = 0; i < item.numOfMaterials; i++) {
		auto const& m = item.object.materials[i];
		std::print("  mat[{}] '{}': verts={}, Ka=({},{},{}), Kd=({},{},{}), tex='{}'\n",
			i, m.name, item.mesh[i].vertexCount,
			m.ambient[0], m.ambient[1], m.ambient[2],
			m.diffuse[0], m.diffuse[1], m.diffuse[2],
			m.diffuse_texname);
	}


	return item;
}

int main( int aArgc, char* aArgv[] ) try
{
	// Load runtime configuration
	RuntimeConfig const config = load_configuration( aArgc, aArgv );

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
	glfwWindowHint(GLFW_DEPTH_BITS, 24);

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

	glfwWindowHint( GLFW_DEPTH_BITS, 24 );

#	if !defined(NDEBUG)
	// When building in debug mode, request an OpenGL debug context. This
	// enables additional debugging features. However, this can carry extra
	// overheads. We therefore do not do this for release builds.
	glfwWindowHint( GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE );
#	endif // ~ !NDEBUG

	GLFWwindow* window = glfwCreateWindow(
		config.window.initialWidth,
		config.window.initialHeight,
		cfg::kWindowTitle,
		nullptr, nullptr
	);

	if( !window )
	{
		char const* msg = nullptr;
		int ecode = glfwGetError( &msg );
		throw Error( "glfwCreateWindow() failed with '{}' ({})", msg, ecode );
	}

	GLFWWindowDeleter windowDeleter{ window };

	// Get actual framebuffer size.
	int iwidth, iheight;
	glfwGetFramebufferSize( window, &iwidth, &iheight );

	// Local resources

	// Set up event handling
	InputState istate{};

	glfwSetWindowUserPointer( window, &istate );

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

	glEnable( GL_FRAMEBUFFER_SRGB );
	glEnable( GL_TEXTURE_CUBE_MAP_SEAMLESS );

	glClearColor( 0.85f, 0.85f, 0.85f, 0.85f );

	// TODO: global GL setup goes here
	glEnable(GL_DEPTH_TEST);

	OGL_CHECKPOINT_ALWAYS();

	glViewport( 0, 0, iwidth, iheight );

	// Other initialization & loading
	OGL_CHECKPOINT_ALWAYS();	

	Camera camera;
	camera.set_projection( make_perspective_projection( 
		config.camera.fov * std::numbers::pi_v<float> / 180.f,
		iwidth/float(iheight),
		config.camera.nearDist, config.camera.farDist 
	) );

	if( config.cameraFile )
	{
		camera.load_from_file( config.cameraFile.value().c_str() );
	}


	
	
	// TODO: load your resources (scene data, shader programs, ...) here
	ShaderProgram prog ({
		{GL_VERTEX_SHADER, config.scene.defaultVertShader}, 
		{GL_FRAGMENT_SHADER, config.scene.defaultFragShader}
	});

	
	Item baseScene = create_item(config.scene.baseSceneOBJ.c_str());
	
	int numOfInstances = config.scene.extraOBJ.size();
	std::vector<Item> instance_items;
	instance_items.resize(numOfInstances);
		 for (int i = 0; i < numOfInstances; i++) {
			instance_items[i] = create_item(config.scene.extraOBJ[i].c_str());
		//	std::print("hi we are: {}\n", i);
		 }
	
	


	OGL_CHECKPOINT_ALWAYS();

	// Main loop
	auto last = Clock::now();

	while( !glfwWindowShouldClose( window ) )
	{
		// Check if window was resized.
		{
			int nwidth, nheight;
			glfwGetFramebufferSize( window, &nwidth, &nheight );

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

			if( iwidth != nwidth || iheight != nheight )
			{
				camera.set_projection( make_perspective_projection( 
					config.camera.fov * std::numbers::pi_v<float> / 180.f,
					nwidth/float(nheight),
					config.camera.nearDist, config.camera.farDist 
				) );

				glViewport( 0, 0, nwidth, nheight );

				iwidth = nwidth;
				iheight = nheight;
			}
		}

		// Update state
		auto const now = Clock::now();
		float dt = std::chrono::duration_cast<Secondsf>(now-last).count();
		last = now;
		
		update_from_input( istate, camera, dt );
		
		//TODO: update state
		auto identityMatrix = make_identity<Mat44f>();
	//	Mat44f model_to_world = make_rotation_y();
		Mat33f normalMatrix = mat44_to_mat33(transpose(invert(identityMatrix)));
		
		

		Mat44f projCameraWorld = camera.projection() * camera.world_to_camera() ;


		// Draw scene
		OGL_CHECKPOINT_DEBUG();

		//TODO: draw frame
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glUseProgram(prog.programId());

		glUniformMatrix3fv(1, 1, GL_TRUE, normalMatrix.data());
		glUniformMatrix4fv(11, 1, GL_TRUE, identityMatrix.data());

		Vec3f lightDir = normalize(config.scene.sunDirection);
			glUniform1f(7, std::numbers::pi_v<float>);
		//get camera

		//because we do
		auto invertedCamera = invert(camera.world_to_camera());

		Vec3f cameraPos = {invertedCamera[0, 3], invertedCamera[1, 3], invertedCamera[2, 3]};

		glUniform3f(8, cameraPos.x, cameraPos.y, cameraPos.z);
		
		glUniformMatrix4fv(0, 1, GL_TRUE, projCameraWorld.data());
		glUniform3fv(2, 1, &lightDir.x);

		glUniform3f(3, config.scene.sunColor.x, config.scene.sunColor.y, config.scene.sunColor.z);
		glUniform3f(4, config.scene.sceneAmbient.x, config.scene.sceneAmbient.y, config.scene.sceneAmbient.z);

		for (std::size_t i =0; i < baseScene.numOfMaterials; i++) {
			if (baseScene.mesh[i].vertexCount == 0) continue;

			std::array<float, 3> material_ambient = baseScene.object.materials[i].ambient;
			std::array<float, 3> material_diffuse = baseScene.object.materials[i].diffuse;
			std::array<float, 3> material_specular = baseScene.object.materials[i].specular;

			glUniform3f(5, material_ambient[0], material_ambient[1], material_ambient[2]);
			glUniform3f(6, material_diffuse[0], material_diffuse[1], material_diffuse[2]);
			glUniform3f(9, material_specular[0], material_specular[1], material_specular[2]);
			glUniform1f(10, baseScene.object.materials[i].shininess);

			glBindVertexArray( baseScene.mesh[i].vao );

			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, baseScene.mesh[i].texture);

			glDrawArrays( GL_TRIANGLES, 0, baseScene.mesh[i].vertexCount );

		}

		





		for (auto const& instance: config.scene.instances) {
			auto index = instance.extraObjectIndex; //so we know which object to draw

			Vec3f position = instance.position;
			float rx = instance.rotationX;
			float ry =  instance.rotationY;
			float rz = instance.rotationZ;
		//	std::print("x:{}, y: {}, z: {}\n", rx, ry, rz);

			
			Mat44f Rx= make_rotation_x(rx);
			Mat44f Ry= make_rotation_y(ry);
			Mat44f Rz= make_rotation_z(rz );
			Mat44f T =  make_translation(position);
			Mat44f model2world = T * Rx * Ry * Rz;
			normalMatrix = mat44_to_mat33(transpose(invert(model2world)));

			projCameraWorld = camera.projection() * camera.world_to_camera() * model2world;
			glUniformMatrix4fv(0, 1, GL_TRUE, projCameraWorld.data());
			glUniformMatrix3fv(1, 1, GL_TRUE, normalMatrix.data());
			glUniformMatrix4fv(11, 1, GL_TRUE, model2world.data());

			//each instance, we need to draw every material type

			for (std::size_t i =0; i < instance_items[index].numOfMaterials; i++) {
				if (instance_items[index].mesh[i].vertexCount==0) continue;
				auto current = instance_items[index].object.materials[i];

				//std::print("i: {}\n", i);
				std::array<float, 3> material_ambient = current.ambient;
				std::array<float, 3> material_diffuse = current.diffuse;
				std::array<float, 3> material_specular = current.specular;
			
				glUniform3f(5, material_ambient[0], material_ambient[1], material_ambient[2]);
				glUniform3f(6, material_diffuse[0], material_diffuse[1], material_diffuse[2]);
				glUniform3f(9, material_specular[0], material_specular[1], material_specular[2]);
				glUniform1f(10, instance_items[index].object.materials[i].shininess);


				glBindVertexArray( instance_items[index].mesh[i].vao );

				glActiveTexture(GL_TEXTURE0);
				glBindTexture(GL_TEXTURE_2D, instance_items[index].mesh[i].texture);

				glDrawArrays( GL_TRIANGLES, 0, instance_items[index].mesh[i].vertexCount );
			
			
			}

		
		}


		OGL_CHECKPOINT_DEBUG();

		// Display results
		glfwSwapBuffers( window );

		// Let GLFW process events
		glfwPollEvents();

		glBindVertexArray(0);
		glUseProgram(0);
	}

	// Cleanup.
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

	void glfw_callback_key_( GLFWwindow* aWindow, int aKey, int, int aAct, int )
	{
		if( GLFW_KEY_ESCAPE == aKey && GLFW_PRESS == aAct )
		{
			glfwSetWindowShouldClose( aWindow, GLFW_TRUE );
			return;
		}

		if( auto* state = static_cast<InputState*>(glfwGetWindowUserPointer( aWindow )) )
		{
			if( process_key( *state, aKey, aAct, aWindow ) )
				return;
		}
	}

	void glfw_callback_motion_( GLFWwindow* aWindow, double aX, double aY )
	{
		if( auto* state = static_cast<InputState*>(glfwGetWindowUserPointer( aWindow )) )
		{
			if( process_motion( *state, float(aX), float(aY), aWindow ) )
				return;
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

