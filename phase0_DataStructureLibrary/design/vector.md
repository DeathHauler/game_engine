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


# Vector Design Specification v1

## Purpose

A dynamically resizable contiguous array capable of storing elements of arbitrary type `T`.

### Goals

* Contiguous storage
* Dynamic growth
* O(1) indexed access
* Ownership of allocated memory
* Deep-copy semantics

---

# Class Definition

```cpp
template<typename T>
class vector
```

---

# Class State

## Private Attributes

### `T* ptr`

Pointer to the beginning of the allocated storage block.

Properties:

* May be `nullptr` when capacity is 0.
* Owns the memory it points to.
* Must be released by the vector destructor.

### `size_t size`

Number of valid elements currently stored.

Example:

```
[10][20][30][?][?]

size = 3
```

Valid elements:

```
ptr[0]
ptr[1]
ptr[2]
```

### `size_t capacity`

Total number of elements that can be stored before reallocation is required.

Example:

```
size = 3
capacity = 5
```

Two unused slots remain.

---

# Class Invariants

The following conditions must always be true after any public method completes.

### Invariant 1

```
0 <= size <= capacity
```

### Invariant 2

If:

```
capacity == 0
```

then:

```
ptr == nullptr
```

### Invariant 3

If:

```
capacity > 0
```

then:

```
ptr points to valid allocated memory
```

### Invariant 4

Elements in:

```
[0, size)
```

contain valid stored values.

### Invariant 5

Elements in:

```
[size, capacity)
```

represent reserved space.

Contents are unspecified.

---

# Private Methods

## resize(required_capacity)

### Purpose

Increase storage capacity until:

```
capacity >= required_capacity
```

### Input

```cpp
size_t required_capacity
```

### Output

None.

### Preconditions

```
required_capacity > capacity
```

### Algorithm

1. Compute new capacity.

```cpp
new_capacity = max(1, capacity);

while (new_capacity < required_capacity)
{
    new_capacity *= 2;
}
```

2. Allocate new storage.
3. Copy existing elements.
4. Release old storage.
5. Update:

```
ptr
capacity
```

### Postconditions

```
capacity >= required_capacity
```

All existing elements are preserved.

### Complexity

```
O(n)
```

where:

```
n = size
```

---

# Public Methods

## Default Constructor

### Signature

```cpp
vector()
```

### Purpose

Create an empty vector.

### Postconditions

```cpp
ptr = nullptr;
size = 0;
capacity = 0;
```

### Complexity

```
O(1)
```

---

## Size Constructor

### Signature

```cpp
vector(size_t count)
```

### Purpose

Create a vector containing `count` elements.

### Input

```
count
```

Number of elements.

### Algorithm

1. Determine required capacity.
2. Allocate memory.
3. Set:

```cpp
size = count;
```

### Postconditions

```
size == count
capacity >= count
```

### Complexity

```
O(count)
```

---

## Value Constructor

### Signature

```cpp
vector(size_t count, const T& value)
```

### Purpose

Create a vector containing `count` copies of `value`.

### Example

```cpp
vector<int> v(5, 3);
```

Result:

```
3 3 3 3 3
```

### Postconditions

```
size == count
```

Every element equals:

```
value
```

### Complexity

```
O(count)
```

---

## Copy Constructor

### Signature

```cpp
vector(const vector& other)
```

### Purpose

Perform a deep copy.

### Input

Another vector.

### Algorithm

1. Copy:

```
size
capacity
```

2. Allocate new memory.
3. Copy all elements.

### Postconditions

```
this->ptr != other.ptr
```

Storage is independent.

Contents are identical.

### Complexity

```
O(size)
```

---

## Destructor

### Signature

```cpp
~vector()
```

### Purpose

Release owned memory.

### Algorithm

```cpp
delete[] ptr;
```

### Postconditions

Allocated memory has been released.

### Complexity

```
O(1)
```

---

## Copy Assignment Operator

### Signature

```cpp
vector& operator=(const vector& other)
```

### Purpose

Replace current contents with a deep copy of another vector.

### Example

```cpp
a = b;
```

### Postconditions

Contents are identical.

Storage is independent.

### Complexity

```
O(size)
```

---

# Element Access

## operator[]

### Signature

```cpp
T& operator[](size_t index)
```

### Purpose

Access an element by index.

### Input

```
index
```

### Preconditions

```
index < size
```

### Output

Reference to element at `index`.

### Complexity

```
O(1)
```

---

# Modifiers

## push_back

### Signature

```cpp
void push_back(const T& value)
```

### Purpose

Append an element to the end of the vector.

### Algorithm

If:

```
size == capacity
```

call:

```cpp
resize(size + 1);
```

Store:

```
value
```

at:

```cpp
ptr[size]
```

Increment:

```cpp
size
```

### Postconditions

```
size increased by 1
```

Last element equals:

```
value
```

All previous elements remain unchanged.

### Complexity

```
O(1) amortized
O(n) during reallocation
```

---

## pop_back

### Signature

```cpp
T pop_back()
```

### Purpose

Remove and return the last element.

### Preconditions

```
size > 0
```

### Algorithm

1. Store the last element.
2. Decrement size.
3. Return the stored value.

### Postconditions

```
size decreased by 1
```

### Complexity

```
O(1)
```

---

# Future Additions

```cpp
at()
front()
back()
clear()
reserve()
shrink_to_fit()
empty()
size()
capacity()
begin()
end()
```

---

# Testing Checklist

### Construction

```cpp
vector<int> a;
vector<int> b(10);
vector<int> c(10, 5);
```

### Copying

```cpp
vector<int> a(5, 3);
vector<int> b(a);
```

Verify:

```cpp
b[0] = 100;
```

does not modify:

```cpp
a[0]
```

### push_back

```cpp
vector<int> v;
v.push_back(1);
v.push_back(2);
v.push_back(3);
```

Verify:

```
size == 3
```

### pop_back

```cpp
auto value = v.pop_back();
```

Verify:

```
value == previous last element
size decreased by 1
```

### Resize

Push enough elements to trigger multiple reallocations and verify:

* Existing elements remain unchanged.
* Capacity grows geometrically.
* No memory leaks occur.


# Testing
## Bugs Exposed Via Testing 
### Issue 1 :- Increment size_  Before Checking size_>capacity_
Inside `vector.push_back(int value)` , the steps were:-
1. Increment size_
2. Check if size_>capacity_
   1. If True `vector.resize()`
3. Add Value to vector

This was causing an infinite loop conflict with Test `test_push_back()` . 
Reason turned out to be that when size_==capacity_ , the increment would push it up to greater than , thus activating resize() and never letting the vector reach the state size_ == capacity_
Solution was to **interchange order of steps One and Two.**