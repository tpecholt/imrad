project (imrad)

# The editor core. src/app/ contains the Android front end and platform
# implementation; it is compiled only by android/app/CMakeLists.txt, so it is
# excluded from the desktop build.
file(GLOB SRC "*.cpp" "*.h")
if (WIN32)
  set(SRC ${SRC} "app.rc")
endif()

add_executable(imrad WIN32
   ${SRC}
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/version.h"
    @ONLY
)
target_include_directories(imrad
PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}
	"${CMAKE_CURRENT_BINARY_DIR}"
)

set(OpenGL_GL_PREFERENCE "GLVND")
find_package(OpenGL REQUIRED)

target_compile_definitions(imrad
PUBLIC
	IMRAD_WITH_LOAD_TEXTURE
	IMRAD_WITH_MINIZIP
	IMRAD_WITH_GETTEXT
	STBI_WINDOWS_UTF8
)

target_link_libraries(imrad
	fa
	glfw
	httplib
	imgui
	libintl
	minizip
	nfd
	stb
	${OPENGL_LIBRARIES}
	${CMAKE_DL_LIBS}
	${MISC_FRAMEWORKS}
)

install(FILES "imrad.h" DESTINATION "include/")
install(TARGETS imrad DESTINATION ".")
