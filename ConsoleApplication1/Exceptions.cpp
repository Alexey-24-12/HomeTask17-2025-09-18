#include "Exceptions.h"

const char* EmptyListException::what() const noexcept
{
    return "Ошибка: попытка удаления из пустого списка!";
}