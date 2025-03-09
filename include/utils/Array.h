#pragma once
#include <utils/types.h>
#include <initializer_list>
#include <iterator>
#include <type_traits>
#include <limits.h>

namespace utils {
    template <typename T>
    class Array;

    template <typename T>
    class ArrayIterator {
        public:
            using iterator_category = std::random_access_iterator_tag;
            using value_type        = T;
            using reference         = T&;
            using pointer           = T*;
            using difference_type   = unsigned long long;

            ArrayIterator(T* ele);

            reference operator* () const;
            pointer operator->() const;

            ArrayIterator<T>& operator++();
            ArrayIterator<T>& operator--();

            difference_type operator-(const ArrayIterator<T>& it) const;

            ArrayIterator<T> operator+(const difference_type& diff) const;
            ArrayIterator<T> operator-(const difference_type& diff) const;
            ArrayIterator<T>& operator+=(const difference_type& diff);
            ArrayIterator<T>& operator-=(const difference_type& diff);

            reference operator[] (const difference_type& offset) const;

            bool operator==(const ArrayIterator<T>& it) const;
            bool operator!=(const ArrayIterator<T>& it) const;
            bool operator<(const ArrayIterator<T>& it) const;
            bool operator>(const ArrayIterator<T>& it) const;
            bool operator>=(const ArrayIterator<T>& it) const;
            bool operator<=(const ArrayIterator<T>& it) const;

            operator ArrayIterator<const T>() const;

        protected:
            T* m_ptr;
    };

    template <typename T>
    class ArrayView {
        public:
            using iterator = ArrayIterator<T>;
            using const_iterator = ArrayIterator<const T>;
            using PointerTp = std::remove_pointer_t<std::remove_cvref_t<T>>*;

            ArrayView(Array<T>* target, u32 from, u32 size);
            ~ArrayView();

            iterator begin();
            const_iterator begin() const;
            iterator end();
            const_iterator end() const;
            T& last();
            const T& last() const;

            u32 size() const;
            u32 viewOffset() const;
            u32 viewSize() const;
            Array<T>* target() const;

            T& operator[](u32 idx);
            const T& operator[](u32 idx) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T&>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T*>> each(F&& cb);

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T&, u32>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T*, u32>> each(F&& cb);

            // element -> do_break
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T&>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T*>> each(F&& cb);

            // element, index -> do_break
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T&, u32>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T*, u32>> each(F&& cb);

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, bool> some(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, bool> some(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, Array<T>> filter(F&& cb)  const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, Array<T>> filter(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, const PointerTp> find(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, PointerTp> find(F&& cb);

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, const PointerTp> find(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, PointerTp> find(F&& cb);

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, i64> findIndex(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, i64> findIndex(F&& cb) const;

            // element
            template <typename F, typename M = std::invoke_result_t<F, T>>
            std::enable_if_t<std::is_invocable_r_v<M, F, T>, Array<M>> map(F&& cb) const;

            // element, index
            template <typename F, typename M = std::invoke_result_t<F, T, u32>>
            std::enable_if_t<std::is_invocable_r_v<M, F, T, u32>, Array<M>> map(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, T>, void> sort(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, T>, Array<T>> sorted(F&& cb) const;

        protected:
            Array<T>* m_target;
            u32 m_offset;
            u32 m_size;
    };

    template <typename T>
    class ConstArrayView {
        public:
            using const_iterator = ArrayIterator<const T>;
            using PointerTp = std::remove_pointer_t<std::remove_cvref_t<T>>*;

            ConstArrayView(const Array<T>* target, u32 from, u32 size);
            ~ConstArrayView();

            const_iterator begin() const;
            const_iterator end() const;
            const T& last() const;

            u32 size() const;
            u32 viewOffset() const;
            u32 viewSize() const;
            Array<T>* target() const;

            const T& operator[](u32 idx) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, const T&>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, const T*>> each(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, const T&, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, const T*, u32>> each(F&& cb) const;

            // element -> do_break
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, const T&>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, const T*>> each(F&& cb) const;

            // element, index -> do_break
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, const T&, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, const T*, u32>> each(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, bool> some(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, bool> some(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, Array<T>> filter(F&& cb)  const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, Array<T>> filter(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, const PointerTp> find(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, const PointerTp> find(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, i64> findIndex(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, i64> findIndex(F&& cb) const;

            // element
            template <typename F, typename M = std::invoke_result_t<F, T>>
            std::enable_if_t<std::is_invocable_r_v<M, F, T>, Array<M>> map(F&& cb) const;

            // element, index
            template <typename F, typename M = std::invoke_result_t<F, T, u32>>
            std::enable_if_t<std::is_invocable_r_v<M, F, T, u32>, Array<M>> map(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, T>, Array<T>> sorted(F&& cb) const;

        protected:
            const Array<T>* m_target;
            u32 m_offset;
            u32 m_size;
    };


    template <typename T>
    class Array {
        public:
            using iterator = ArrayIterator<T>;
            using const_iterator = ArrayIterator<const T>;
            using PointerTp = std::remove_pointer_t<std::remove_cvref_t<T>>*;

            Array();
            Array(const Array<T>& rhs);
            Array(u32 reserveCount);
            Array(std::initializer_list<T> list);
            Array(const ArrayView<T>& rhs);
            ~Array();

            iterator begin();
            const_iterator begin() const;
            iterator end();
            const_iterator end() const;
            T* data();
            const T* data() const;
            T& last();
            const T& last() const;

            template <typename ...Args> void emplace(Args... args);
            template <typename ...Args> void emplaceAt(u32 at, Args... args);

            void push(const T& v);
            void insert(u32 at, const T& v);
            void insert(u32 at, const Array<T>& v);
            void insert(u32 at, std::initializer_list<T> list);
            void swap(u32 a, u32 b);
            
            T pop(bool fromFront = false);
            void remove(u32 from, u32 count = 1);
            Array<T> extract(u32 from, u32 count = UINT_MAX, bool doRemove = true);
            ArrayView<T> view(u32 from, u32 count = UINT_MAX);
            ConstArrayView<T> view(u32 from, u32 count = UINT_MAX) const;

            void clear(bool doFreeMem = false);
            void reserve(u32 count, bool doExpandSize = false);
            u32 size() const;
            u32 capacity() const;

            Array<T> concat(const Array<T>& arr) const;
            Array<T> concat(std::initializer_list<T> list) const;
            void append(const Array<T>& arr);
            void append(std::initializer_list<T> list);

            T& operator[](u32 idx);
            const T& operator[](u32 idx) const;
            Array<T>& operator=(const Array<T>& rhs);
            Array<T>& operator=(std::initializer_list<T> list);

            template <typename O>
            std::enable_if_t<std::is_pointer_v<T> && std::is_pointer_v<O>, Array<O>&>
            cast();
            
            template <typename O>
            std::enable_if_t<std::is_pointer_v<T> && std::is_pointer_v<O>, const Array<O>&>
            cast() const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T&>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T*>> each(F&& cb);

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T&, u32>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_v<F, T*, u32>> each(F&& cb);

            // element -> do_break
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T&>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T*>> each(F&& cb);

            // element, index -> do_break
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>> each(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T&, u32>> each(F&& cb);

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T*, u32>> each(F&& cb);

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, bool> some(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, bool> some(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, Array<T>> filter(F&& cb)  const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, Array<T>> filter(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, const PointerTp> find(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, PointerTp> find(F&& cb);

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, const PointerTp> find(F&& cb) const;

            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, PointerTp> find(F&& cb);

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T>, i64> findIndex(F&& cb) const;

            // element, index
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, u32>, i64> findIndex(F&& cb) const;

            // element
            template <typename F, typename M = std::invoke_result_t<F, T>>
            std::enable_if_t<std::is_invocable_r_v<M, F, T>, Array<M>> map(F&& cb) const;

            // element, index
            template <typename F, typename M = std::invoke_result_t<F, T, u32>>
            std::enable_if_t<std::is_invocable_r_v<M, F, T, u32>, Array<M>> map(F&& cb) const;

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, T>, void> sort(F&& cb);

            // element
            template <typename F>
            std::enable_if_t<std::is_invocable_r_v<bool, F, T, T>, Array<T>> sorted(F&& cb) const;

            /**
             * @brief Sets the size of the array without constructing the elements
             * 
             * @param size New size of the array
             */
            void setSizeUnsafe(u32 size);

            /**
             * @brief Constructs a "typeless" Array that can be casted to an array of some type, as
             * long as the type it's casted to has the specified element size.
             * 
             * This is similar to `new (ptr) Array<T>(capacity)`, except that:
             * 
             * - It initializes the array size to the specified value so you can manually construct
             *   the elements
             * 
             * - Type `T` used to call this function will be ignored (you can pass anything except reference types)
             * 
             * @param arrPtr Pointer to memory that should hold the Array
             * @param size Size of the Array
             * @param capacity Capacity of the Array
             * @param elementSize Size of the element type that the Array will hold
             * @return Pointer to the array's data block, or null if capacity is 0
             */
            static void* constructUnsafe(void* arrPtr, u32 size, u32 capacity, u32 elementSize);

        protected:
            friend class ArrayView<T>;
            friend class ConstArrayView<T>;
            void expand(u32 minDelta = 1);

            u32 m_size;
            u32 m_capacity;
            T* m_data;
    };

    template <typename T> struct is_array : std::false_type {};
    template <typename X> struct is_array<Array<X>> : std::true_type {};
    template <typename T> inline constexpr bool is_array_v = is_array<T>::value;
    template <typename T> struct array_element_type { using type = void; };
    template <typename X> struct array_element_type<Array<X>> { using type = X; };
    template <typename X> using array_element_type_t = typename array_element_type<X>::type;
};