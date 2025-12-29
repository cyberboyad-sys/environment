// عزيزي الطالب، هذا ملف مثال، ولك كامل الحرية في تعديله
// ذكرت الغاية والمراجع لجميع المكاتب المستخدمة.

// !---> ينصح بقراءة الملف بأكلمه <---! //

// ---- تضمين المكاتب الخارجية ---- //

// من أجل استخدام اصدار حديث من الأوبن جي ال
// لا بد من استخدام مكتبة وسيطة
// GLAD: https://github.com/Dav1dde/glad, https://glad.dav1d.de/
// المرجع: https://docs.gl/ أو https://devdocs.io/
#include <glad/glad.h>

// لإنشاء نفاذة البرنامج، ومعالجة دخل المستخدم
// نستخدم مكتبة وسيطة بدل التعامل مع توابع نظام التشغيل مباشرة
// GLFW: https://www.glfw.org/
#include <GLFW/glfw3.h>

// للتعامل مع الأشعة والمصفوفات الرياضية
// وانشاء مصفوفات تحويلات هندسية وإسقاط
// GLM: OpenGL Mathematics: https://github.com/g-truc/glm/
// دليل المستخدم: https://github.com/g-truc/glm/blob/master/manual.md
// لربما من الأحسن الإعتماد على التتمة التلقائية أثناء الكتابة،
// أو قراءة ملفات التوريس مباشرة.
#include <glm/glm.hpp>
#include <glm/ext.hpp>

// لتفعيل دعم الطباعة بالمكتبة السابقة
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/io.hpp>

// ---- تضمين المكاتب الاساسية ---- //

#include <string>
#include <vector>
#include <iostream>

// ---- تضمين ترويسات المشروع ---- //

#include "basic-shape.hpp"
#include "textured-shape.hpp"

// ---- قيم مساعدة ---- //

// تعريف مجموعة من الألوان
namespace Colors
{
	glm::vec3 red{ 1.f, 0.f, 0.f };
	glm::vec3 green{ 0.f, 1.f, 0.f };
	glm::vec3 blue{ 0.f, 0.f, 1.f };

	glm::vec3 white{ 1.f, 1.f, 1.f };
	glm::vec3 black{ 0.f, 0.f, 0.f };

	glm::vec3 yellow{ 1.f, 1.f, 0.f };
	glm::vec3 magenta{ 1.f, 0.f, 1.f };
	glm::vec3 cyan{ 0.f, 1.f, 1.f };
}


// ---- البرنامج ---- //

class Application
{
public:
	// ---- متحولات البرنامج ---- //

	// نستخدم صف مساعد لتبسيط عملية الرسم
	Example::BasicShape shape;

	glm::mat4 transform = { 1.0f };
	glm::mat4 camera = { 1.0f };

	// ---- مراحل حياة البرنامج ---- //

	// تابع يستدعى مرة واحدة عند بدئ البرنامج.
	// مناسب لإنشاء النماذج وتحديد موضعها الابتدائي
	// وتحميل الصور على الذاكرة.
	void onInit()
	{
		using namespace Colors;

		shape = Example::BasicShape({
			// الموقع (x, y, z), اللون
			{ {0.0f, 0.0f, 0.8f }, red }, // الزاوية العلوية
			{ {0.0f, 0.5f, -0.5f}, green }, // الزاوية السفلية - اليمينية
			{ {0.0f, -0.5f, -0.5f}, blue }, // الزاوية السفلية - اليسارية
			});
	}

	// تابع يستدعى في كل مرّة ترسم فيها الشاشة
	// يستدعى قبل التابع onDraw
	// يأخذ معطيين: عدّاد للثواني منذ تشغيل البرنامج
	// وعدّاد للثواني بين كل مرة تسرم فيها الشاشة
	// مناسب لإجراء لتحديث مواضع المجسّمات.
	void onUpdate(float t, float dt)
	{
		transform = glm::identity<glm::mat4>();
		transform = glm::rotate(transform, glm::radians(t * 60.0f), { 0.0f, 0.0f, 1.0f });
		transform = glm::translate(transform, { 0.0f, 0.0f, glm::sin(glm::radians(t * 45.0f)) * 0.1f - 0.1f });
	}

	// تابع يستدعى في كل مرّة ترسم فيها الشاشة
	// يستدعى بعد التابع onDraw
	// يأخذ معطيين: عدّاد للثواني منذ تشغيل البرنامج
	// وعدّاد للثواني بين كل مرة تسرم فيها الشاشة
	// مناسب لإجراء لتحديث مواضع المجسّمات.
	void onDraw(float t, float dt)
	{
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shape.render(transform, camera);
	}

	// تابع يستدعى مرة واحدة عند نهاية البرنامج
	// مناسب لحفظ تقدّم المستخدم في اللعبة أو إعدادات البرنامج.
	void onExit()
	{

	}

	// ---- تحديث الكاميرا ---- //

	// يستدعى قبل التابع onUpdate
	// يأخذ نفس المعطيات
	void updateCamera(float t, float dt)
	{
		// بعد الكاميرا عن المركز
		float distance = 2.4f;

		// تعديل معلم الإحداثيات ليصبح مثل البرنامج
		// Blender
		glm::mat4 view = glm::lookAt(
			glm::vec3{ distance, 0.0f, 0.0f },
			glm::vec3{ 0.0f, 0.0f, 0.0f },
			glm::vec3{ 0.0f, 0.0f, 1.0f });

		// حساب نسبة العرض على الطول للنافذة
		int width, height;
		glfwGetWindowSize(window, &width, &height);
		float aspect = static_cast<float>(width) / static_cast<float>(height);

		// مصفوفة الإسقاط
		glm::mat4 projection = glm::perspective(
			glm::radians(45.0f), aspect, 0.1f, 1000.0f);

		camera = projection * view;
	}

	// ---- انشاء النافذة ---- //

	GLFWwindow* window;

	void initializeWindowAndGraphics(int width, int height, const char* windowTitle)
	{
		// تحديد إعدادات الرسوميات المرغوبة
		glfwWindowHint(GLFW_DEPTH_BITS, 24); // ذاكرة العمق
		// استخدام الاصدار 3.3 من الأوبن جي اي
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		// استخدام اعدادات التوافقية للتوفير الدعم لتوابع الليغسي.
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

		// إنشاء نافذة البرنامجة
		window = glfwCreateWindow(width, height, windowTitle, NULL, NULL);
		if (!window)
		{
			glfwTerminate();
			std::exit(-1);
		}

		// توجيه عمليات الرسم للتفيذ على النافذة
		glfwMakeContextCurrent(window);

		glfwSwapInterval(1); // تفعيل المزامنة الشاقولية مع الشاشة.

		// تشغيل مكتبة الرسوميات.
		if (!gladLoadGL()) {
			std::cerr << "Failed to initialize GLAD (OpenGL)!" << std::endl;
			std::exit(-1);
		}

		// تفعيل اختبار العمق لتحقيق الرسم ثلاثي البعد.
		glEnable(GL_DEPTH_TEST);
	}

	// ---- معالجة الأحداث وتحقيق دورة الحياة ---- //

	float lastFrameTime; // عدّاد الزمن في الإطار السابق.

	void runEventLoop()
	{
		onInit();

		glfwSetFramebufferSizeCallback(window, Application::glfw_resize_callback);

		// الحلقة المستمرة لعمل ورسم البرنامج
		while (!glfwWindowShouldClose(window))
		{
			float t = static_cast<float>(glfwGetTime());
			float dt = t - lastFrameTime;
			lastFrameTime = t;

			updateCamera(t, dt);

			onUpdate(t, dt);
			onDraw(t, dt);

			glfwSwapBuffers(window);

			// معالجة الأحداث
			glfwPollEvents();
		}
		
		onExit();
	}

	static void glfw_resize_callback(GLFWwindow* window, int width, int height)
	{
		glViewport(0, 0, width, height); // تحديث أبعاد النافذة المرسومة.
	}
};

int main(int argc, char** args)
{
	if (!glfwInit())
		return -1;

	Application application;
	application.initializeWindowAndGraphics(
		800, 600, "OpenGL Application (GLFW, VS)");
	application.runEventLoop();

	glfwTerminate();
}