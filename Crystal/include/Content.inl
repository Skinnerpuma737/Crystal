#pragma once

namespace Cry {
	template<typename T>
	T& AssetHandle<T>::operator *() {
		return Content::GetAsset<T>(mHandle);
	}
}
