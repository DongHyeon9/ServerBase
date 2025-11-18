#pragma once
#include "Allocator.h"

template<typename T, uint64 SIZE>
using Array = std::array<T, SIZE>;

template<typename T>
using Vector = std::vector<T, STLAllocator<T>>;

template<typename T>
using List = std::list<T, STLAllocator<T>>;

template<typename KEY, typename VALUE, typename PRED = std::less<KEY>>
using Map = std::map<KEY, VALUE, PRED, STLAllocator<std::pair<const KEY, VALUE>>>;

template<typename KEY, typename PRED = std::less<KEY>>
using Set = std::set<KEY, PRED, STLAllocator<const KEY>>;

template<typename T>
using Deque = std::deque<T, STLAllocator<T>>;

template<typename T,typename CONTAINER=Deque<T>>
using Queue = std::queue<T, CONTAINER>;

template<typename T, typename CONTAINER = Deque<T>>
using Stack = std::stack<T, CONTAINER>;

template<typename T, typename CONTAINER=Vector<T>,typename PRED=std::less<typename CONTAINER::value_type>>
using PriorityQueue = std::priority_queue<T, CONTAINER, PRED>;

using String = std::basic_string<char, std::char_traits<char>, STLAllocator<char>>;
using WString = std::basic_string<wchar_t, std::char_traits<wchar_t>, STLAllocator<wchar_t>>;

template<typename KEY,typename VALUE,typename HASHER = std::hash<KEY>,typename KEY_EQUAL=std::equal_to<KEY>>
using HashMap = std::unordered_map<KEY, VALUE, HASHER, KEY_EQUAL, STLAllocator<std::pair<const KEY, VALUE>>>;

template<typename KEY, typename HASHER = std::hash<KEY>, typename KEY_EQUAL = std::equal_to<KEY>>
using HashSet = std::unordered_set<KEY, HASHER, KEY_EQUAL, STLAllocator<KEY>>;