#include "pch\pch.h"
#include "ChaguiConverter.h"
#include <gemilib/UTF8.h>

void ChaguiConverter::Start()
{
	json chaguiJson = Convert(svg);

	std::ofstream ofs{ outJson };
	if (ofs && ofs.is_open())
	{
		ofs << chaguiJson.dump(2);
		ofs.close();
	}
	else
	{
		VCU_ASSERT(false && "指定のjsonファイル作成に失敗しちゃった");
	}
}

void ChaguiConverter::Update()
{
}

json ChaguiConverter::Convert(Resource<Svg>& _svg)
{
	ComPtr<ID2D1SvgDocument> doc = _svg.Get().document;

	ComPtr<ID2D1SvgElement> elem{};
	doc->GetRoot(&elem);

	json j{};
	j["version"] = "1.0.1";
	j["content"] = DumpSvgElement(elem);

	return j;
}

std::string ChaguiConverter::GetTagName(ComPtr<ID2D1SvgElement> _elem)
{
	UINT32 len = _elem->GetTagNameLength();
	std::wstring name(len + 1, L'\0');
	if (FAILED(_elem->GetTagName(name.data(), static_cast<UINT32>(name.size())))) {
		return {};
	}
	name.resize(len);
	return gemilib::WideToUTF8(name);
}

std::string ChaguiConverter::GetIdName(ComPtr<ID2D1SvgElement> _elem)
{
	if (!_elem->IsAttributeSpecified(L"id"))
	{
		return{};
	}

	UINT32 length{};
	HRESULT hResult = _elem->GetAttributeValueLength(L"id", D2D1_SVG_ATTRIBUTE_STRING_TYPE_SVG, &length);

	if (FAILED(hResult) || length <= 0)
	{
		return {};
	}
	std::wstring idNameW(static_cast<size_t>(length) + 1, L'\0');
	hResult = _elem->GetAttributeValue(
		L"id",
		D2D1_SVG_ATTRIBUTE_STRING_TYPE_SVG,
		idNameW.data(),
		length + 1);
	if (FAILED(hResult))
	{
		return {};
	}
	idNameW.resize(wcslen(idNameW.c_str()));
	std::string idName = gemilib::DecodeFigmaSvgIdToUTF8(idNameW);
	return idName;
}

json ChaguiConverter::DumpSvgElement(ComPtr<ID2D1SvgElement> _elem)
{
	if (!_elem)
	{
		return {};  //　要素ないなら無視
	}

	json value{};

	value["tag"] = GetTagName(_elem);
	value["id"] = GetIdName(_elem);

	// 全属性を検索
	UINT32 attrCount = _elem->GetSpecifiedAttributeCount();
	for (UINT32 i = 0; i < attrCount; i++)
	{
		UINT32 nameLen = 0;
		if (FAILED(_elem->GetSpecifiedAttributeNameLength(i, &nameLen))) continue;

		std::wstring attrNameW(nameLen + 1, L'\0');
		BOOL isInherited = FALSE;
		if (SUCCEEDED(_elem->GetSpecifiedAttributeName(
			i, attrNameW.data(), static_cast<UINT32>(attrNameW.size()), &isInherited)))
		{
			attrNameW.resize(nameLen);
			std::string attrName = isInherited ? std::format("{}(inherited)", gemilib::WideToUTF8(attrNameW)) : std::format("{}", gemilib::WideToUTF8(attrNameW));

			value["attributes"].push_back(attrName);
		}
	}

	// 子要素を探索
	ComPtr<ID2D1SvgElement> firstChild{};
	_elem->GetFirstChild(&firstChild);

	if (!firstChild)
	{
		return value;  // 子要素がない
	}

	ComPtr<ID2D1SvgElement> current = firstChild;
	while (current)
	{
		json childValue = DumpSvgElement(current);

		value["childs"][childValue["id"]] = childValue;

		ComPtr<ID2D1SvgElement> next;
		HRESULT hr = _elem->GetNextChild(current.Get(), &next);
		if (FAILED(hr) || !next) break;
		current = next;
	}

	return value;
}
