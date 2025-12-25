#include "Contact.h"

Contact::Contact(int id, const QString &name, const QString &number)
    : id(id), name(name), number(number)
{
}
QString Contact::GetName() const
{
    return name;
}
QString Contact::GetNumber() const
{
    return number;
}
int Contact::GetId() const
{
    return id;
}
