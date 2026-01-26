#include <cstdint>       // 替代 <stdint.h>
#include <cstdlib>       // 替代 <stdlib.h>
#include <cstring>
#include <cassert>
#include <cstdio>        // 替代 <stdio.h>
#include <cerrno>        // 替代 <errno.h>
#include <unistd.h>      // POSIX头文件保持.h（无C++版本）
#include <arpa/inet.h>   // POSIX头文件保持.h
#include <sys/socket.h>  // POSIX头文件保持.h
#include <netinet/ip.h>  // POSIX头文件保持.h
#include <fcntl.h>
#include <iostream>
#include <string>      
#include <vector>

static void msg(const std::string& msg) { 
    std::cerr << msg << '\n';
}

static void msg_err(const std::string& msg){
    std::cerr <<"[errno:"<<errno<<"]"<< msg;
}

static void die(const std::string& msg){
    int err = errno;
    std::cerr << "[" << err << "] " << msg << '\n';
    abort();
}

static void fd_set_nb(int fd){
    errno = 0;
    int flags = fcntl(fd, F_GETFL, 0);
    if (errno) {
        die("fcntl error");
        return;
    }

    flags |= O_NONBLOCK;
    errno = 0;
    (void)fcntl(fd, F_SETFL, flags); 
    if (errno){
        die("fcntl");
    }
}

// static int32_t read_all(int fd,std::string& buf, size_t n,size_t offset){
//     if (buf.size() < offset + n){
//          return -1;
//         }
    
//     size_t tot=0;
//     while (tot < n) {             
//         ssize_t rv = read(fd, buf.data()+offset, n - tot);  // 关键：读剩余部分
//         if (rv <= 0) return -1;
//         tot += (size_t)rv;        // 仅增加偏移量
//     }
//     return 0;
// }

// static int32_t write_all(int fd,std::string& buf, size_t n){
//     if (buf.size() < n){
//          return -1;
//         }
    
//     size_t tot = 0;
//     while (tot < n) {             
//         ssize_t rv = write(fd, buf.data(), n - tot);  // 读剩余部分
//         if (rv <= 0) return -1;
//         tot += (size_t)rv;        // 仅增加偏移量
//     }
//     return 0;
// }

// const size_t max_k_msg = 4096;

// static int32_t one_request(int connfd){
//     // 4 bytes header
//     std::string rbuf(4+max_k_msg,'\0');
//     errno = 0;
//     int32_t err = read_all(connfd, rbuf, 4,0);
//     if (err){
//         msg(errno == 0 ? "EOF" : "read() error");
//         return err;
//     }

//     uint32_t len_n;
//     memcpy(&len_n, rbuf.data(), 4);
//     uint32_t len = ntohl(len_n);
    
    
//     if (len > max_k_msg) {
//         msg("too long");
//         return -1;
//     }

//     // request body
//     err = read_all(connfd, rbuf, len,4);
//     if (err) {
//         msg("read() error");
//         return err;
//     }
//     // do something
//     std::cout<<"clients says: "<<std::string_view(&rbuf[4], len)<<'\n';

//     // reply using the same protocol
//     std::string reply = "world";
//     std::string wbuf(4+reply.size(),'\0');
//     len = (uint32_t)reply.size();
//     uint32_t len_n_response = htonl(len);  // 转换为网络字节序
//     memcpy(wbuf.data(), &len_n_response, 4);
//     memcpy(wbuf.data()+4, reply.data(), len);
//     return write_all(connfd, wbuf, 4 + len);
// }


