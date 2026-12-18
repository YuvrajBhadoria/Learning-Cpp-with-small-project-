// Before

// #include <iostream>
// #include <cstdlib>
// #include <cstring>

// struct Buffer {
//     char* data = nullptr;
//     size_t size = 0;
//     size_t capacity = 0;
// };

// void append(Buffer* buf, const char* data, size_t len) {

//     char* temp = (char*)malloc(buf->size + len);

//     if (buf->size > 0) {
//         memcpy(temp, buf->data, buf->size);
//     }

//     memcpy(temp + buf->size, data, len);

//     free(buf->data);

//     buf->size += len;
//     buf->capacity = buf->size;

//     buf->data = (char*)malloc(buf->capacity);

//     memcpy(buf->data, temp, buf->size);

//     free(temp);
// }

// void consume(Buffer* buf, size_t n) {

//     size_t remaining = buf->size - n;

//     char* temp = (char*)malloc(remaining);

//     memcpy(temp, buf->data + n, remaining);

//     free(buf->data);

//     buf->data = temp;
//     buf->size = remaining;
//     buf->capacity = remaining;
// }

// void destroy(Buffer* buf) {

//     free(buf->data);

//     buf->data = nullptr;
//     buf->size = 0;
//     buf->capacity = 0;
// }

// int main() {

//     Buffer buf;

//     append(&buf, "HELLO", 5);
//     append(&buf, " WORLD", 6);
//     append(&buf, " CACHEX", 7);

//     std::cout.write(buf.data, buf.size);
//     std::cout << '\n';

//     consume(&buf, 6);

//     std::cout.write(buf.data, buf.size);
//     std::cout << '\n';

//     destroy(&buf);
// }



//After

#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cstdint>

struct Buffer {
    char* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
    size_t head = 0;
};
//Could you increasing capacity when necessary by cap *= 2 then conditions
//could remove the consumed bytes from physical memory whenever needed in append
void append(Buffer* buf, const char* data, size_t len) {
    
    size_t offset = -1 ;
    std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(data);
    std::uintptr_t start = reinterpret_cast<std::uintptr_t>(buf->data);
    std::uintptr_t end = reinterpret_cast<std::uintptr_t>(buf->data + buf->size);
    
    size_t old_buf_size = buf->size;
    buf->size += len;
    buf->capacity += len;
    
    if (buf->size <= 0) {
        buf->data = (char*)malloc(buf->capacity);

        if (!buf->data) {
            buf->size -= len;
            buf->capacity -= len;
            return;
        }
    } else {
        
        if (addr >= start && addr < end){
            offset = addr-start;
        }

        char* newdata = (char*)realloc(buf->data, buf->capacity);

        if (!newdata) {
            buf->size -= len;
            buf->capacity -= len;
            return;
        }

        buf->data = newdata;
    }
    if(offset != -1)
    memcpy(buf->data + old_buf_size, buf->data + offset, len);
    else
    memcpy(buf->data + old_buf_size, data, len);
}

bool consume(Buffer* buf, size_t n) {
    if (!buf || n > buf->size)
        return false;

    buf->head += n;
    buf->size -= n;

    if (buf->size == 0)
        buf->head = 0;

    return true;
}

void destroy(Buffer* buf) {

    free(buf->data);

    buf->data = nullptr;
    buf->size = 0;
    buf->capacity = 0;
    buf->head = 0;
}

int main() {

    Buffer buf;

    append(&buf, "HELLO", 5);
    append(&buf, " WORLD", 6);
    append(&buf, " CACHEX", 7);

    std::cout.write(buf.data, buf.size);
    std::cout << '\n';

    consume(&buf, 6);

    std::cout.write(buf.data, buf.size);
    std::cout << '\n';

    destroy(&buf);
}