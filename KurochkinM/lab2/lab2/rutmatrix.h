#pragma once
#include "..\Lab2\utmatrix.h"
#include <stdexcept>


template <class ValType>
TVector<ValType>::TVector(int s, int si) {
    if (s<0 || s>MAX_VECTOR_SIZE) throw std::out_of_range("out of range");
    if (si < 0 || (s > 0 && si >= s) || (s == 0 && si > 0)) throw std::out_of_range("out of range");
    Size = s; StartIndex = si;
    int k = Size - StartIndex;
    pVector = (k > 0) ? new ValType[k]() : nullptr;
}

template <class ValType>
TVector<ValType>::TVector(const TVector& v) {
    Size = v.Size; StartIndex = v.StartIndex;
    int k = Size - StartIndex;
    if (k > 0) {
        pVector = new ValType[k];
        int j = 0;
        while (j < k) { pVector[j] = v.pVector[j]; ++j; }
    }
    else pVector = nullptr;
}

template <class ValType>
TVector<ValType>::~TVector() {
    delete[] pVector;
}

template <class ValType>
ValType& TVector<ValType>::operator[](int pos) {
    if (pos < StartIndex || pos >= Size) throw std::out_of_range("out of range");
    int off = pos - StartIndex;
    return pVector[off];
}

template <class ValType>
const ValType& TVector<ValType>::operator[](int pos) const {
    if (pos < StartIndex || pos >= Size) throw std::out_of_range("out of range");
    int off = pos - StartIndex;
    return pVector[off];
}

template <class ValType>
bool TVector<ValType>::operator==(const TVector& v) const {
    if (this == &v) return true;
    if (Size != v.Size || StartIndex != v.StartIndex) return false;
    int k = Size - StartIndex;
    int idx = 0;
    while (idx < k) {
        if (pVector[idx] != v.pVector[idx]) return false;
        ++idx;
    }
    return true;
}

template <class ValType>
bool TVector<ValType>::operator!=(const TVector& v) const {
    return !(*this == v);
}

template <class ValType>
TVector<ValType>& TVector<ValType>::operator=(const TVector& v) {
    if (this == &v) return *this;
    int oldK = Size - StartIndex;
    int newK = v.Size - v.StartIndex;
    if (oldK != newK) {
        ValType* tmp = (newK > 0) ? new ValType[newK] : nullptr;
        delete[] pVector;
        pVector = tmp;
    }
    Size = v.Size; StartIndex = v.StartIndex;
    int t = 0;
    while (t < newK) { pVector[t] = v.pVector[t]; ++t; }
    return *this;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const ValType& val) const {
    TVector<ValType> r(*this);
    int k = Size - StartIndex;
    int i = 0;
    while (i < k) { r.pVector[i] = r.pVector[i] + val; ++i; }
    return r;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const ValType& val) const {
    TVector<ValType> r(*this);
    int k = Size - StartIndex;
    int i = 0;
    while (i < k) { r.pVector[i] = r.pVector[i] - val; ++i; }
    return r;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator*(const ValType& val) const {
    TVector<ValType> r(*this);
    int k = Size - StartIndex;
    int i = 0;
    while (i < k) { r.pVector[i] = r.pVector[i] * val; ++i; }
    return r;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) throw std::invalid_argument("invalid size");
    TVector<ValType> r(*this);
    int k = Size - StartIndex;
    int i = 0;
    while (i < k) { r.pVector[i] = r.pVector[i] + v.pVector[i]; ++i; }
    return r;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) throw std::invalid_argument("invalid size");
    TVector<ValType> r(*this);
    int k = Size - StartIndex;
    int i = 0;
    while (i < k) { r.pVector[i] = r.pVector[i] - v.pVector[i]; ++i; }
    return r;
}

template <class ValType>
ValType TVector<ValType>::operator*(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) throw std::invalid_argument("invalid size");
    ValType acc = ValType();
    int k = Size - StartIndex;
    int i = 0;
    while (i < k) { acc += pVector[i] * v.pVector[i]; ++i; }
    return acc;
}


inline int check_matrix_size(int s) {
    if (s<0 || s>MAX_MATRIX_SIZE) throw std::out_of_range("out of range");
    return s;
}

template <class ValType>
TMatrix<ValType>::TMatrix(int s) :TVector<TVector<ValType>>(check_matrix_size(s)) {
    int row = 0;
    while (row < s) {
        this->pVector[row] = TVector<ValType>(s, row);
        ++row;
    }
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix<ValType>& mt) :TVector<TVector<ValType>>(mt) {}

template <class ValType>
TMatrix<ValType>::TMatrix(const TVector<TVector<ValType>>& mt) : TVector<TVector<ValType>>(mt) {}

template <class ValType>
bool TMatrix<ValType>::operator==(const TMatrix<ValType>& mt) const {
    return TVector<TVector<ValType>>::operator==(mt);
}

template <class ValType>
bool TMatrix<ValType>::operator!=(const TMatrix<ValType>& mt) const {
    return TVector<TVector<ValType>>::operator!=(mt);
}

template <class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator=(const TMatrix<ValType>& mt) {
    TVector<TVector<ValType>>::operator=(mt);
    return *this;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+(const TMatrix<ValType>& mt) const {
    return TVector<TVector<ValType>>::operator+(mt);
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator-(const TMatrix<ValType>& mt) const {
    return TVector<TVector<ValType>>::operator-(mt);
}