// no-game-data: synthetic
#ifndef MISSED_H
#define MISSED_H

template<class T> class TList {
public:
	T *Data;
	int Num;
	void Remove( int Index );
	int IsEmpty() const;
};

// An inline member outside its class is compiled into whoever calls it.
template<class T> inline void TList<T>::Remove( int Index ) {
	volatile int Keep = Index;

	Num -= Keep;
}

// Has no finding of its own.
template<class T> inline int TList<T>::IsEmpty() const {
	return Num == 0;
}

struct FPadded {
	int First, pad1[2], Last;
	void (*pad2)( int );
};

// Copies one element. The compiler that built it leaves T out of the symbol.
template<class T> void CopyElement( T *To, const T *From ) {
	*To = *From;
}

#endif
