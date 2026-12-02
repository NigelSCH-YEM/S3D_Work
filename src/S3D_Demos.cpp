class Demo
{
public:
	virtual void Load(S3D_Renderer* renderer) {}
	virtual void Unload(S3D_Renderer* renderer) {}

	virtual void Update(S3D_Renderer* renderer) {}
	virtual void Draw(S3D_Renderer* renderer) {}
};

// Screen-space gradient
class Demo1 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		float t = sinf(GetTime()) * 0.5f + 0.5f;
		//Color color = WHITE;
		//color.g++; // "Overflow"  -- wraps from highest (255) to lowest (0)
		//color.g--; // "Underflow" -- wraps from lowest (0) to 255 (highest)
		// If you pass a value less than 0.0 or greater than 1.0 to ColorFromNormalized, expect problems!
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width  - 1);
				float v = y / (float)(renderer->height - 1);
				Color color = ColorFromNormalized({ u, v, t, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

// NDC circle
class Demo2 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width - 1);
				float v = y / (float)(renderer->height - 1);
				Vector3 ndc = S3D_ScreenToNDC(renderer, { x, y }); // [-1..1]

				// Visualize how S3D_ScreenToNDC transforms uvs to screen centre
				//ndc = Vector3Clamp(ndc, Vector3Zeros, Vector3Ones);
				//Color color = ColorFromNormalized({ ndc.x, ndc.y, 0.0f, 1.0f });

				// ColorFromNormalized will overflow unless we clamp!
				float d = Vector3Length(ndc);
				d = fminf(d, 1.0f);
				Color color = ColorFromNormalized({ d, d, d, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

// Lab 3 (pre-Thursday the 19th at 8am)  --MISSED--
class Demo3 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);

		S3D_Rectangle rec{};
		rec.min.x = renderer->width * 0.4f;
		rec.min.y = renderer->height * 0.4f;
		rec.max.x = renderer->width * 0.6f;
		rec.max.y = renderer->height * 0.6f;

		// Functions you need to implement and test:
		S3D_DrawLineX(renderer, 100, 0, renderer->width - 1, RED);
		S3D_DrawLineY(renderer, 100, 0, renderer->height - 1, GREEN);
		S3D_DrawRectangle(renderer, rec, BLUE);
		S3D_DrawRectangleLines(renderer, rec, MAGENTA);

		Vector2i mouse = S3D_GetMousePosition(renderer);
		S3D_DrawLine(renderer, renderer->width / 2, renderer->height / 2, mouse.x, mouse.y, MAROON, PURPLE);

		int radius = 5;
		if (S3D_CheckScreenContainsCircle(renderer, mouse.x, mouse.y, radius))
		{
			S3D_DrawCircle(renderer, mouse.x, mouse.y, 5, VIOLET);
		}
	}
};

// Alternate lab 3 (After Thursday the 19th at 8am)
class Demo4 : public Demo
{
public:
	std::vector<Vector3> triangle_vertices;
	std::vector<Vector3> plane_vertices;
	std::vector<uint16_t> plane_indices;

	S3D_Mesh sphere;

	void Load(S3D_Renderer* renderer) final
	{
		triangle_vertices.resize(3);
		triangle_vertices[0] = { 0.0f, 0.5f, 0.0f };
		triangle_vertices[1] = { -0.5f, -0.5f, 0.0f };
		triangle_vertices[2] = { 0.5f, -0.5f, 0.0f };

		plane_vertices.resize(4);
		plane_vertices[0] = { 0.75f,  0.75f, 0.0f };	// top-right
		plane_vertices[1] = { -0.75f,  0.75f, 0.0f };	// top-left
		plane_vertices[2] = { -0.75f, -0.75f, 0.0f };	// bottom-left
		plane_vertices[3] = { 0.75f, -0.75f, 0.0f };	// bottom-right

		plane_indices.resize(6);
		plane_indices[0] = 0;
		plane_indices[1] = 1;
		plane_indices[2] = 2;
		plane_indices[3] = 0;
		plane_indices[4] = 2;
		plane_indices[5] = 3;

		S3D_LoadMeshSphere(&sphere);
		TraceLog(LOG_INFO, "RENDER THIS SPHERE");
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		//S3D_DrawTriangleWireframes(renderer, triangle_vertices[0], triangle_vertices[1], triangle_vertices[2], RED);

		/*for (size_t i = 0; i < plane_indices.size(); i += 3)
		{
			uint16_t index0 = plane_indices[i + 0];
			uint16_t index1 = plane_indices[i + 1];
			uint16_t index2 = plane_indices[i + 2];


			Vector3 ndc0 = plane_vertices[index0];
			Vector3 ndc1 = plane_vertices[index1];
			Vector3 ndc2 = plane_vertices[index2];

			S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, RED);
		}*/

		Matrix rotation = MatrixRotateY(100.0f * GetTime() * DEG2RAD);
		for (size_t i = 0; i < sphere.indices.size(); i += 3)
		{
			uint16_t index0 = sphere.indices[i + 0];
			uint16_t index1 = sphere.indices[i + 1];
			uint16_t index2 = sphere.indices[i + 2];

			Vector3 ndc0 = sphere.positions[index0];
			Vector3 ndc1 = sphere.positions[index1];
			Vector3 ndc2 = sphere.positions[index2];

			ndc0 *= rotation;
			ndc1 *= rotation;
			ndc2 *= rotation;

			S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, BLUE);
		}
	}

};

class Demo5 : public Demo
{
public:

	S3D_Mesh plane;
	S3D_Mesh sphere;
	S3D_Mesh head;
	S3D_Camera camera;

	// Planet struct for creation
	struct Planet 
	{
		float radius;
		float rotation_speed;
		float orbit_speed;
		Vector3 translation;
		Color color;
	};

	// Planets Array 
	Planet planets[9] = 
	{
		{ 5.0f, 1.0f / 48.0f, 0.0f, Vector3UnitX * 0.0f, ORANGE }, // Sun
		{ 0.5f, 1.0f / 117.0f, 1.0f / 0.5f, Vector3UnitX * 10.0f, RED }, // Mercury
		{ 1.0f, 1.0f / 486.0f, 1.0f / 0.87f, Vector3UnitX * 20.0f, YELLOW }, // Venus
		{ 2.0f, 1.0f / 2.0f, 1.0f / 1.0f, Vector3UnitX * 30.0f, GREEN }, // Earth
		{ 0.5f, 1.0f / 1.03f, 1.0f / 1.88f, Vector3UnitX * 25.0f, Color(128, 0, 32) }, // Mars
		{ 4.0f, 1.0f / 0.8f, 1.0f / 11.0f, Vector3UnitX * 50.0f, YELLOW }, // Jupiter
		{ 3.0f, 1.0f / 1.0f, 1.0f / 29.0f, Vector3UnitX * 60.0f, ORANGE }, // Saturn
		{ 3.5f, 1.0f / 1.6f, 1.0f / 84.0f, Vector3UnitX * 70.0f, PURPLE }, // Uranus
		{ 5.0f, 1.0f / 48.0f, 1.0f / 164.0f, Vector3UnitX * 80.0f, BLUE } // Neptune
	};

	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshPlane(&plane);
		S3D_LoadMeshSphere(&sphere);
		S3D_LoadMeshObj(&head, "./assets/meshes/head.obj");

		S3D_CameraLookAt(&camera, { 75.0f, 60.0f, 45.0f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.0f, renderer->width / (float)renderer->height, 0.01f, 1000.0f);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_CameraUpdate(&camera, 50.0f, 50.0f);

		Matrix view = S3D_CameraViewMatrix(camera);
		Matrix proj = S3D_CameraProjMatrix(camera);
		float time = GetTime();

		// Uses the planets array to draw each planet with its own transformation matrix
		for (int i = 0; i < 9; i++)
		{
			Planet planet = planets[i];
			Matrix scale = MatrixScale(planet.radius, planet.radius, planet.radius);
			Matrix self_rotation = MatrixRotateZ(planet.rotation_speed * time);
			Matrix orbit_radius = MatrixTranslate(planet.translation.x, planet.translation.y, planet.translation.z);
			Matrix orbit_rotation = MatrixRotateY(planet.orbit_speed * time);
			Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
			Matrix mvp = world * view * proj;
			S3D_DrawMeshWireframes(renderer, sphere, mvp, planet.color);
		}

		//{
		//	float sun_radius = 5.0f;
		//	float rotation_speed = 1.0f / 48.0f;
		//	float orbit_speed = 0.0f;
		//	Vector3 translation = Vector3UnitX * 0.0f;
		//	Matrix scale = MatrixScale(sun_radius, sun_radius, sun_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, ORANGE);
		//}	
		//// Mercury
		//{
		//	float mercury_radius = 0.5f;
		//	float rotation_speed = 1.0f / 117.0f;
		//	float orbit_speed = 1.0f / 0.5f;
		//	Vector3 translation = Vector3UnitX * 10.0f;
		//	Color color = RED;

		//	Matrix scale = MatrixScale(mercury_radius, mercury_radius, mercury_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}
		//// Venus
		//{
		//	float venus_radius = 1.0f;
		//	float rotation_speed = 1.0f / 486.0f;
		//	float orbit_speed = 1.0f / 0.87f;
		//	Vector3 translation = Vector3UnitX * 20.0f;
		//	Color color = YELLOW;
		//	Matrix scale = MatrixScale(venus_radius, venus_radius, venus_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}
		//// Earth
		//{
		//	float earth_radius = 2.0f;
		//	float rotation_speed = 1.0f / 2.0f;
		//	float orbit_speed = 1.0f / 1.0f;
		//	Vector3 translation = Vector3UnitX * 30.0f;
		//	Color color = GREEN;
		//	Matrix scale = MatrixScale(earth_radius, earth_radius, earth_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}
		//// Mars
		//{
		//	float mars_radius = 0.5f;
		//	float rotation_speed = 1.0f / 1.03f;
		//	float orbit_speed = 1.0f / 1.88f;
		//	Vector3 translation = Vector3UnitX * 25.0f;
		//	Color color = Color(128, 0, 32); // BURGUNDY
		//	Matrix scale = MatrixScale(mars_radius, mars_radius, mars_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}
		//// Jupiter
		//{
		//	float jupiter_radius = 4.0f;
		//	float rotation_speed = 1.0f / 0.8f;
		//	float orbit_speed = 1.0f / 11.0f;
		//	Vector3 translation = Vector3UnitX * 50.0f;
		//	Color color = YELLOW;

		//	Matrix scale = MatrixScale(jupiter_radius, jupiter_radius, jupiter_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}
		//// Saturn
		//{
		//	float saturn_radius = 3.0f;
		//	float rotation_speed = 1.0f / 1.0f;
		//	float orbit_speed = 1.0f / 29.0f;
		//	Vector3 translation = Vector3UnitX * 60.0f;
		//	Color color = ORANGE;

		//	Matrix scale = MatrixScale(saturn_radius, saturn_radius, saturn_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}
		//// Uranus
		//{
		//	float uranus_radius = 3.5f;
		//	float rotation_speed = 1.0f / 1.6f;
		//	float orbit_speed = 1.0f / 84.0f;
		//	Vector3 translation = Vector3UnitX * 70.0f;
		//	Color color = PURPLE;
		//	Matrix scale = MatrixScale(uranus_radius, uranus_radius, uranus_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}
		//// Neptune
		//{
		//	float neptune_radius = 5.0f;
		//	float rotation_speed = 1.0f / 48.0f;
		//	float orbit_speed = 1.0f / 164.0f;
		//	Vector3 translation = Vector3UnitX * 80.0f;
		//	Color color = BLUE;

		//	Matrix scale = MatrixScale(neptune_radius, neptune_radius, neptune_radius);
		//	Matrix self_rotation = MatrixRotateZ(rotation_speed * time);
		//	Matrix orbit_radius = MatrixTranslate(translation.x, translation.y, translation.z);
		//	Matrix orbit_rotation = MatrixRotateY(orbit_speed * time);
		//	Matrix world = scale * self_rotation * orbit_radius * orbit_rotation;
		//	Matrix mvp = world * view * proj;
		//	S3D_DrawMeshWireframes(renderer, sphere, mvp, color);
		//}

		// Optional challenges NOT required for Lab 4:
		// 1. Automate planet drawing by looping through an array of planets and constructing their transformation matrices
		// 2. Give each planet some moons!!!
	}
};
