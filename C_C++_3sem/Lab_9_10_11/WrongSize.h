#if !defined(WRONGSIZE_H)
#define WRONGSIZE_H

#include "IBaseError.h"



class WrongSize : public IBaseError {
private:
	const char* m_error{};

public:

	explicit WrongSize(const char* error) : m_error{ error } {}

	//~WrongSize() override = default;

	const char* what() const noexcept override { return m_error; }


};







#endif