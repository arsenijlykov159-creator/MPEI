#if !defined(OUTOFRANGE) 
#define OUTOFRANGE

#include "IBaseError.h"


class OutOfRange final : public IBaseError {
private:
	const char* m_error{};

public:
	explicit OutOfRange(const char* error) : m_error{ error } {}

	~OutOfRange() = default;

	const char* what() const override { return m_error; }
};


#endif