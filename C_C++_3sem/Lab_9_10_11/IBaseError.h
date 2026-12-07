#if !defined(IBASEERROR_H)
#define IBASEERROR_H



class IBaseError {
public:
	virtual const char* what() const noexcept = 0;

	virtual ~IBaseError() = 0;
};


inline IBaseError::~IBaseError() = default;


#endif