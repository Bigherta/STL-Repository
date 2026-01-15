#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include <climits>
#include <cmath>
#include <cstddef>
#include "exceptions.hpp"

namespace sjtu
{
    /**
     * a data container like std::vector
     * store data in a successive memory and support random access.
     */
    template<typename T>
    class vector
    {
    public:
        /**
         * TODO
         * a type for actions of the elements of a vector, and you should write
         *   a class named const_iterator with same interfaces.
         */
        /**
         * you can see RandomAccessIterator at CppReference for help.
         */
        T *data;
        bool *is_placed;
        size_t capacity;
        size_t length;
        class const_iterator;
        class iterator
        {
            // The following code is written for the C++ type_traits library.
            // Type traits is a C++ feature for describing certain properties of a
            // type. For instance, for an iterator, iterator::value_type is the type
            // that the iterator points to. STL algorithms and containers may use
            // these type_traits (e.g. the following typedef) to work properly. In
            // particular, without the following code,
            // @code{std::sort(iter, iter1);} would not compile.
            // See these websites for more information:
            // https://en.cppreference.com/w/cpp/header/type_traits
            // About value_type:
            // https://blog.csdn.net/u014299153/article/details/72419713 About
            // iterator_category: https://en.cppreference.com/w/cpp/iterator
        public:
            using difference_type = std::ptrdiff_t;
            using value_type = T;
            using pointer = T *;
            using reference = T &;
            using iterator_category = std::output_iterator_tag;

        private:
            /**
             * TODO add data members
             *   just add whatever you want.
             */
            T *ptr = nullptr;
            vector *vec = nullptr;

        public:
            iterator(T *ptr_ = nullptr, vector *vec_ = nullptr) : ptr(ptr_), vec(vec_) {}
            /**
             * return a new iterator which pointer n-next elements
             * as well as operator-
             */
            iterator operator+(const int &n) const
            {
                // TODO
                return iterator(ptr + n, vec);
            }
            iterator operator-(const int &n) const
            {
                // TODO
                return iterator(ptr - n, vec);
            }
            // return the distance between two iterators,
            // if these two iterators point to different vectors, throw
            // invaild_iterator.
            int operator-(const iterator &rhs) const
            {
                // TODO
                if (vec != rhs.vec)
                    throw invalid_iterator();
                return std::abs(ptr - rhs.ptr);
            }
            iterator &operator+=(const int &n)
            {
                // TODO
                ptr += n;
                return *this;
            }
            iterator &operator-=(const int &n)
            {
                // TODO
                ptr -= n;
                return *this;
            }
            /**
             * TODO iter++
             */
            iterator operator++(int)
            {
                iterator temp = *this;
                ++ptr;
                return temp;
            }
            /**
             * TODO ++iter
             */
            iterator &operator++()
            {
                ++ptr;
                return *this;
            }
            /**
             * TODO iter--
             */
            iterator operator--(int)
            {
                iterator temp = *this;
                --ptr;
                return temp;
            }
            /**
             * TODO --iter
             */
            iterator &operator--()
            {
                --ptr;
                return *this;
            }
            /**
             * TODO *it
             */
            T &operator*() const { return *ptr; }
            /**
             * an operator to check whether two iterators are same (pointing to the
             * same memory address).
             */
            bool operator==(const iterator &rhs) const
            {
                if (vec == rhs.vec && ptr == rhs.ptr)
                    return true;
                return false;
            }
            bool operator==(const const_iterator &rhs) const
            {
                if (vec == rhs.vec && ptr == rhs.ptr)
                    return true;
                return false;
            }
            /**
             * some other operator for iterator.
             */
            bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
            bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
        };
        /**
         * TODO
         * has same function as iterator, just for a const object.
         */
        class const_iterator
        {
        public:
            using difference_type = std::ptrdiff_t;
            using value_type = T;
            using pointer = T *;
            using reference = T &;
            using iterator_category = std::output_iterator_tag;
            const_iterator(const T *ptr_ = nullptr, const vector *vec_ = nullptr) : ptr(ptr_), vec(vec_) {}
            const_iterator(const iterator &other) : ptr(other.ptr), vec(other.vec) {}
            /**
             * return a new iterator which pointer n-next elements
             * as well as operator-
             */
            const_iterator operator+(const int &n) const
            {
                // TODO
                return const_iterator(ptr + n, vec);
            }
            const_iterator operator-(const int &n) const
            {
                // TODO
                return const_iterator(ptr - n, vec);
            }
            // return the distance between two iterators,
            // if these two iterators point to different vectors, throw
            // invaild_iterator.
            int operator-(const const_iterator &rhs) const
            {
                // TODO
                if (vec != rhs.vec)
                    throw invalid_iterator();
                return std::abs(ptr - rhs.ptr);
            }
            const_iterator &operator+=(const int &n)
            {
                // TODO
                ptr += n;
                return *this;
            }
            const_iterator &operator-=(const int &n)
            {
                // TODO
                ptr -= n;
                return *this;
            }
            /**
             * TODO iter++
             */
            const_iterator operator++(int)
            {
                const_iterator temp = *this;
                ++ptr;
                return temp;
            }
            /**
             * TODO ++iter
             */
            const_iterator &operator++()
            {
                ++ptr;
                return *this;
            }
            /**
             * TODO iter--
             */
            const_iterator operator--(int)
            {
                const_iterator temp = *this;
                --ptr;
                return temp;
            }
            /**
             * TODO --iter
             */
            const_iterator &operator--()
            {
                --ptr;
                return *this;
            }
            /**
             * TODO *it
             */
            const T &operator*() const { return *ptr; }
            /**
             * an operator to check whether two iterators are same (pointing to the
             * same memory address).
             */
            bool operator==(const iterator &rhs) const
            {
                if (vec == rhs.vec && ptr == rhs.ptr)
                    return true;
                return false;
            }
            bool operator==(const const_iterator &rhs) const
            {
                if (vec == rhs.vec && ptr == rhs.ptr)
                    return true;
                return false;
            }
            /**
             * some other operator for iterator.
             */
            bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
            bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }

        private:
            /*TODO*/
            const T *ptr = nullptr;
            const vector *vec = nullptr;
        };
        /**
         * TODO Constructs
         * At least two: default constructor, copy constructor
         */
        vector() : capacity(1), length(0)
        {
            data = static_cast<T *>(::operator new(capacity * sizeof(T)));
            is_placed = new bool[capacity];
            for (size_t i = 0; i < capacity; ++i)
                is_placed[i] = false;
        }
        vector(const vector &other) : length(other.length), capacity(other.capacity)
        {
            data = static_cast<T *>(::operator new(capacity * sizeof(T)));
            is_placed = new bool[capacity];
            for (size_t i = 0; i < capacity; ++i)
                is_placed[i] = false;
            for (size_t i = 0; i < length; ++i)
            {
                new (data + i) T(other.data[i]);
                is_placed[i] = true;
            }
        }
        /**
         * TODO Destructor
         */
        ~vector()
        {
            for (size_t i = 0; i < length; ++i)
                data[i].~T();
            ::operator delete(data);
            delete[] is_placed;
            capacity = 0;
            length = 0;
        }
        /**
         * TODO Assignment operator
         */
        vector &operator=(const vector &other)
        {
            if (this == &other)
                return *this;
            for (size_t i = 0; i < length; ++i)
                data[i].~T();
            ::operator delete(data);
            delete[] is_placed;
            length = other.length;
            capacity = other.capacity;
            data = static_cast<T *>(::operator new(capacity * sizeof(T)));
            is_placed = new bool[capacity];
            for (size_t i = 0; i < capacity; ++i)
                is_placed[i] = false;
            for (size_t i = 0; i < length; ++i)
            {
                new (data + i) T(other.data[i]);
                is_placed[i] = true;
            }
            return *this;
        }
        /**
         * assigns specified element with bounds checking
         * throw index_out_of_bound if pos is not in [0, size)
         */
        T &at(const size_t &pos)
        {
            if (pos >= length)
                throw index_out_of_bound();
            return data[pos];
        }
        const T &at(const size_t &pos) const
        {
            if (pos >= length)
                throw index_out_of_bound();
            return data[pos];
        }
        /**
         * assigns specified element with bounds checking
         * throw index_out_of_bound if pos is not in [0, size)
         * !!! Pay attentions
         *   In STL this operator does not check the boundary but I want you to do.
         */
        T &operator[](const size_t &pos)
        {
            if (pos >= length)
                throw index_out_of_bound();
            return data[pos];
        }
        const T &operator[](const size_t &pos) const
        {
            if (pos >= length)
                throw index_out_of_bound();
            return data[pos];
        }
        /**
         * access the first element.
         * throw container_is_empty if size == 0
         */
        const T &front() const
        {
            if (length == 0)
                throw container_is_empty();
            return data[0];
        }
        /**
         * access the last element.
         * throw container_is_empty if size == 0
         */
        const T &back() const
        {
            if (length == 0)
                throw container_is_empty();
            return data[length - 1];
        }
        /**
         * returns an iterator to the beginning.
         */
        iterator begin() { return iterator(data, this); }
        const_iterator begin() const { return const_iterator(data, this); }
        const_iterator cbegin() const { return const_iterator(data, this); }
        /**
         * returns an iterator to the end.
         */
        iterator end() { return iterator(data + length, this); }
        const_iterator end() const { return const_iterator(data + length, this); }
        const_iterator cend() const { return const_iterator(data + length, this); }
        /**
         * checks whether the container is empty
         */
        bool empty() const { return length == 0; }
        /**
         * returns the number of elements
         */
        size_t size() const { return length; }
        /**
         * clears the contents
         */
        void clear()
        {
            for (size_t i = 0; i < length; ++i)
                data[i].~T();
            for (size_t i = 0; i < capacity; ++i)
                is_placed[i] = false;
            length = 0;
        }
        /**
         * inserts value before pos
         * returns an iterator pointing to the inserted value.
         */
        iterator insert(iterator pos, const T &value)
        {
            int index = pos - begin(); 

            if (length + 1 > capacity)
            {
                capacity *= 2;
                T *newdata = static_cast<T *>(::operator new(capacity * sizeof(T)));
                bool *newis_placed = new bool[capacity];
                for (size_t i = 0; i < length; ++i)
                {
                    new (newdata + i) T(data[i]);
                    newis_placed[i] = true;
                }
                for (size_t i = length; i < capacity; ++i)
                    newis_placed[i] = false;
                for (size_t i = 0; i < length; ++i)
                    data[i].~T();
                ::operator delete(data);
                data = newdata;
                delete[] is_placed;
                is_placed = newis_placed;
            }

            for (size_t i = length; i > index; --i)
            {
                if (!is_placed[i])
                {
                    new (data + i) T(data[i - 1]);
                    is_placed[i] = true;
                }
                else
                {
                    data[i].~T();
                    new (data + i) T(data[i - 1]);
                }
            }
            if (!is_placed[index])
            {
                new (data + index) T(value);
                is_placed[index] = true;
            }
            else
            {
                data[index].~T();
                new (data + index) T(value);
            }

            ++length;

            return iterator(data + index, this);
        }
        /**
         * inserts value at index ind.
         * after inserting, this->at(ind) == value
         * returns an iterator pointing to the inserted value.
         * throw index_out_of_bound if ind > size (in this situation ind can be size
         * because after inserting the size will increase 1.)
         */
        iterator insert(const size_t &ind, const T &value)
        {
            if (ind > length)
                throw index_out_of_bound();
            return insert(iterator(data + ind, this), value);
        }
        /**
         * removes the element at pos.
         * return an iterator pointing to the following element.
         * If the iterator pos refers the last element, the end() iterator is
         * returned.
         */
        iterator erase(iterator pos)
        {
            int index = pos - begin();
            for (size_t i = index; i < length - 1; ++i) {
                data[i].~T();
                new (data + i) T(data[i + 1]);
            }
            data[length - 1].~T();
            is_placed[length - 1] = false;
            --length;
            if (index == length)
                return end();
            return iterator(data + index, this);
        }
        /**
         * removes the element with index ind.
         * return an iterator pointing to the following element.
         * throw index_out_of_bound if ind >= size
         */
        iterator erase(const size_t &ind)
        {
            if (ind >= length)
                throw index_out_of_bound();
            for (size_t i = ind; i < length - 1; ++i) {
                data[i].~T();
                new (data + i) T(data[i + 1]);
            }
            data[length - 1].~T();
            is_placed[length - 1] = false;
            --length;
            if (ind == length)
                return end();
            return iterator(data + ind, this);
        }
        /**
         * adds an element to the end.
         */
        void push_back(const T &value)
        {
                insert(end(), value);
        }
        /**
         * remove the last element from the end.
         * throw container_is_empty if size() == 0
         */
        void pop_back()
        {
            if (length == 0)
                throw container_is_empty();
            erase(end() - 1);
        }
    };

} // namespace sjtu

#endif
