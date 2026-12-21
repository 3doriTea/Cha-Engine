#include "pch\pch.h"
#include "Svg.h"
#include <Base/Manager/D2DManager.h>
#include <Base/ManagerRegistry.h>

bool cha::SvgRegistry::TryLoad(
    SvgLoadConfig&& _config,
    SvgResource& _out)
{
	ComPtr<IStream> stream{};

	HRESULT hResult = SHCreateStreamOnFileEx(
	    _config.file.wstring().c_str(),
	    STGM_READ,
	    FILE_ATTRIBUTE_NORMAL,
	    FALSE,
	    nullptr,
	    &stream);

	if (FAILED(hResult))
	{
		VCU_ASSERT(SUCCEEDED(hResult) && "SVG読み込みのSHCreateStreamOnFileExに失敗");
		return false;
	}

	hResult = ManagerRegistry::Ref<D2DManager>().RefD2DContext5()->CreateSvgDocument(
	    stream.Get(),
	    { 256.0f, 256.0f },
	    &_out.document);

	if (FAILED(hResult))
	{
		VCU_ASSERT(SUCCEEDED(hResult) && "SVG読み込みのCreateSvgDocumentに失敗");
		return false;
	}

	return true;
}
