#if !defined(IBASEERROR_H)
#define IBASEERROR



class IBaseError {
public:
	virtual const char* what() const = 0;

	~IBaseError() = default;
};

//IBaseError::~IBaseError() = default;


#endif