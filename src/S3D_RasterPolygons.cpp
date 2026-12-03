

void S3D_DrawTriangleWireframes(S3D_Renderer* renderer, Vector3 ndc0, Vector3 ndc1, Vector3 ndc2, Color color0, Color color1 = BLANK, Color color2 = BLANK)
{
	Vector2i v0 = S3D_NDCToScreen(renderer, ndc0);
	Vector2i v1 = S3D_NDCToScreen(renderer, ndc1);
	Vector2i v2 = S3D_NDCToScreen(renderer, ndc2);

	S3D_DrawLine(renderer, v0.x, v0.y, v1.x, v1.y, color0);
	S3D_DrawLine(renderer, v1.x, v1.y, v2.x, v2.y, color0);
	S3D_DrawLine(renderer, v2.x, v2.y, v0.x, v0.y, color0);
}

void S3D_DrawMeshWireframes(S3D_Renderer* renderer, const S3D_Mesh& mesh, Matrix mvp, Color color)
{
	for (size_t i = 0; i < mesh.indices.size(); i += 3)
	{
		uint16_t index0 = mesh.indices[i + 0];
		uint16_t index1 = mesh.indices[i + 1];
		uint16_t index2 = mesh.indices[i + 2];

		Vector3 ndc0 = mesh.positions[index0];
		Vector3 ndc1 = mesh.positions[index1];
		Vector3 ndc2 = mesh.positions[index2];

		ndc0 = MatrixPerspectiveDivide(ndc0, mvp);
		ndc1 = MatrixPerspectiveDivide(ndc1, mvp);
		ndc2 = MatrixPerspectiveDivide(ndc2, mvp);

		S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, color);
	}
}

void S3D_DrawMeshWireframesColor(S3D_Renderer* renderer, const S3D_Mesh& mesh, Matrix mvp, const std::vector<Color>& colors)
{

}

void S3D_DrawMesh(S3D_Renderer* renderer, const S3D_Mesh& mesh, S3D_UniformData uniform, S3D_FragmentShader shader)
{
	// Step 1. Transform all vertices
	std::vector<S3D_Vertex> vertices;
	vertices.resize(mesh.indices.size());
	for (size_t i = 0; i < vertices.size(); i++)
	{
		Vector3 position_local = mesh.positions[mesh.indices[i]];
		Vector3 normal_local = mesh.normals[mesh.indices[i]];
		Vector2 tcoord_local = mesh.tcoords[mesh.indices[i]];

		S3D_Vertex& v = vertices[i];
		v.position = position_local * uniform.world;
		v.normal = normal_local * uniform.normal;
		v.tcoord = tcoord_local;

		v.ndc = MatrixPerspectiveDivide(position_local, uniform.mvp);
		v.screen = S3D_NDCToScreen(renderer, v.ndc);
	}

	// Test our code:
	for (size_t i = 0; i < vertices.size(); i += 3)
	{
		Vector3& ndc0 = vertices[i + 0].ndc;
		Vector3& ndc1 = vertices[i + 1].ndc;
		Vector3& ndc2 = vertices[i + 2].ndc;

		Vector3& n0 = vertices[i + 0].normal;
		Vector3& n1 = vertices[i + 1].normal;
		Vector3& n2 = vertices[i + 2].normal;

		//Vector4 n = { ndc0.x, ndc0.y, ndc0.z, 1.0f };
		//n *= 0.5f;
		//n += 0.5f;
		//Color c1 = ColorFromNormalized(n);

		n0 = Vector3Clamp(n0, Vector3Zeros, Vector3Ones);
		Vector4 norm = { n0.x, n0.y, n0.z, 1.0f };
		Color c2 = ColorFromNormalized(norm);

		S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, c2);
	}
}
