#include "DebugPoint.h"
#include <Base/Manager/ReflectionRenderManager.h>


void DebugPoint::Draw()
{
	auto& dx11 = Get<Dx11Manager>();
	const bool isRefl = Get<ReflectionRenderManager>().IsReflectionRenderering();

	// まずは「通常描画が戻るか」を見るなら一旦コメントアウトして確認
	//if (isRefl)
	//{
	//	return;
	//}

#ifdef USE_IMGUI
	ImGui::Begin("DebugPoint");
	ImGui::InputFloat3("focusPoint", transform.position.v);
	ImGui::End();
#endif  // _DEBUG

	Get<Dx11Manager>().SetShader(shader);
	Get<Dx11Manager>().SetMaterial(transform.GetMaterial());

	const auto& subParts{ model.Get().subParts };
	for (const auto& parts : subParts)
	{
		Get<Dx11Manager>().SetSurface(parts.mesh);
		Get<Dx11Manager>().SetMaterial(parts.material);
		Get<Dx11Manager>().SetMaterial(parts.transformMaterial);
		Get<Dx11Manager>().Draw();
	}
}

void DebugPoint::OnDestroy() {}
