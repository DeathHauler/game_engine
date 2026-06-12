# Spec 
As Written on www.cppreference.com
<br>

The elements are stored contiguously, which means that elements can be accessed not only through iterators, but also using offsets to regular pointers to elements. This means that a pointer to an element of a vector may be passed to any function that expects a pointer to an element of an array.

The storage of the vector is handled automatically, being expanded as needed. Vectors usually occupy more space than static arrays, because more memory is allocated to handle future growth. This way a vector does not need to reallocate each time an element is inserted, but only when the additional memory is exhausted. The total amount of allocated memory can be queried using capacity() function. Extra memory can be returned to the system via a call to shrink_to_fit()[1].

Reallocations are usually costly operations in terms of performance. The reserve() function can be used to eliminate reallocations if the number of elements is known beforehand.

The complexity (efficiency) of common operations on vectors is as follows:

    Random access - constant 𝓞(1).
    Insertion or removal of elements at the end - amortized constant 𝓞(1).
    Insertion or removal of elements - linear in the distance to the end of the vector 𝓞(n).

Member types
Member type 	Definition
value_type 	T
allocator_type 	Allocator
size_type 	unsigned integer type (usually std::size_t)
difference_type 	signed integer type (usually std::ptrdiff_t)
reference 	value_type&
const_reference 	const value_type&
pointer

Allocator::pointer
(until C++11)

std::allocator_traits<Allocator>::pointer
(since C++11)
const_pointer

Allocator::const_pointer
(until C++11)

std::allocator_traits<Allocator>::const_pointer
(since C++11)
iterator

LegacyRandomAccessIterator and LegacyContiguousIterator to value_type
(until C++20)

LegacyRandomAccessIterator, contiguous_iterator, and ConstexprIterator to value_type
(since C++20)
const_iterator

LegacyRandomAccessIterator and LegacyContiguousIterator to const value_type
(until C++20)

LegacyRandomAccessIterator, contiguous_iterator, and ConstexprIterator to const value_type
(since C++20)
reverse_iterator 	std::reverse_iterator<iterator>
const_reverse_iterator 	std::reverse_iterator<const_iterator>

Member functions
(constructor)
constructs the vector
(public member function)
(destructor)
destructs the vector
(public member function)
operator=
assigns values to the container
(public member function)
assign
assigns values to the container
(public member function)
assign_range
(C++23)
assigns a range of values to the container
(public member function)
get_allocator
returns the associated allocator
(public member function)
Element access
at
access specified element with bounds checking
(public member function)
operator[]
access specified element
(public member function)
front
access the first element
(public member function)
back
access the last element
(public member function)
data
direct access to the underlying contiguous storage
(public member function)
Iterators
begincbegin
(C++11)
returns an iterator to the beginning
(public member function)
endcend
(C++11)
returns an iterator to the end
(public member function)
rbegincrbegin
(C++11)
returns a reverse iterator to the beginning
(public member function)
rendcrend
(C++11)
returns a reverse iterator to the end
(public member function)
Capacity
empty
checks whether the container is empty
(public member function)
size
returns the number of elements
(public member function)
max_size
returns the maximum possible number of elements
(public member function)
reserve
reserves storage
(public member function)
capacity
returns the number of elements that can be held in currently allocated storage
(public member function)
shrink_to_fit
(DR*)
reduces memory usage by freeing unused memory
(public member function)
Modifiers
clear
clears the contents
(public member function)
insert
inserts elements
(public member function)
insert_range
(C++23)
inserts a range of elements
(public member function)
emplace
(C++11)
constructs element in-place
(public member function)
erase
erases elements
(public member function)
push_back
adds an element to the end
(public member function)
emplace_back
(C++11)
constructs an element in-place at the end
(public member function)
append_range
(C++23)
adds a range of elements to the end
(public member function)
pop_back
removes the last element
(public member function)
resize
changes the number of elements stored
(public member function)
swap
swaps the contents 