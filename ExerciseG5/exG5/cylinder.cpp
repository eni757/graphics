#include "cylinder.hpp"
#include <vmlib/transform3d.hpp>

#include <numbers>

SimpleMeshData make_cylinder( bool aCapped, std::size_t aSubdivs, Vec3f aColor, Mat44f aPreTransform )
{
	std::vector<Vec3f>pos;
	std::vector<Vec3f>norms;

	float prevY = std::cos(0.f);
	float prevZ = std::sin(0.f);

		for (std::size_t i =0; i <aSubdivs; i++) {
		float const angle = (i +1) / float(aSubdivs) * 2.f * std::numbers::pi_v<float>;

		float y = std::cos(angle);
		float z = std::sin(angle);


		//2 triangles create one segments of cylinders shell
		pos.emplace_back(Vec3f{0.f, prevY, prevZ});
		norms.emplace_back(Vec3f{0.f, prevY, prevZ});
		pos.emplace_back(Vec3f{0.f, y, z});
		norms.emplace_back(Vec3f{0.f, y, z});
		pos.emplace_back(Vec3f{1.f, prevY, prevZ});
		norms.emplace_back(Vec3f{0.f, prevY, prevZ});
		

		pos.emplace_back(Vec3f{0.f, y, z});
		norms.emplace_back(Vec3f{0.f, y, z});
		pos.emplace_back(Vec3f{1.f, y, z});
		norms.emplace_back(Vec3f{0.f, y, z});
		pos.emplace_back(Vec3f{1.f, prevY, prevZ});
		norms.emplace_back(Vec3f{0.f, prevY, prevZ});


		if (aCapped) {
		//make 2 circle
			pos.emplace_back(Vec3f{0.f, prevY, prevZ});	
			norms.emplace_back(Vec3f{-1.f, 0.f, 0.f});
			pos.emplace_back(Vec3f{0.f, 0.f, 0.f});
			norms.emplace_back(Vec3f{0.f, 0.f, 0.f});
			pos.emplace_back(Vec3f{0.f, y, z});
			norms.emplace_back(Vec3f{-1.f, 0.f, 0.f});
			

			pos.emplace_back(Vec3f{1.f, 0.f, 0.f});
			norms.emplace_back(Vec3f{1.f, 0.f, 0.f});
			pos.emplace_back(Vec3f{1.f, prevY, prevZ});
			norms.emplace_back(Vec3f{1.f, 0.f, 0.f});
			pos.emplace_back(Vec3f{1.f, y, z});
			norms.emplace_back(Vec3f{1.f, 0.f, 0.f});
		}


		prevY = y;
		prevZ = z;
		}


	for (auto& p: pos) {
		Vec4f p4{p.x, p.y, p.z, 1.f};
		Vec4f t = aPreTransform * p4;
		t /= t.w;

		p = Vec3f{t.x, t.y, t.z};
	}

	Mat33f const N = mat44_to_mat33(transpose(invert(aPreTransform)));

	for (auto& n:norms) {
		Vec3f n3{n.x, n.y, n.z};
		Vec3f t = N * n3;
		

		n = Vec3f{t.x, t.y, t.z};
	}
	

	std::vector col (pos.size(), aColor);
	return SimpleMeshData(std::move(pos), std::move(col), std::move(norms));
}
