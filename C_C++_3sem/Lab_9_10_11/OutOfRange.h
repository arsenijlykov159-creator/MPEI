#if !defined(OUTOFRANGE_H) 
#define OUTOFRANGE_H

#include "IBaseError.h"


class OutOfRange : public IBaseError {
private:
	const char* m_error{};

public:
	explicit OutOfRange(const char* error) : m_error{ error } {}

	//~OutOfRange() override = default;

	const char* what() const noexcept override { return m_error; }
};


#endif