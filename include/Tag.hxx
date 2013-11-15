#include "Tag.h"

#include <type_traits>

namespace NBT
{

template<typename T>
inline T* Tag::GetTagAs()
{
    static_assert(std::is_base_of<Tag, T>::value, "T must derive from Tag");
    T* castedTag = dynamic_cast<T*>(this);
    return castedTag;
}

}
