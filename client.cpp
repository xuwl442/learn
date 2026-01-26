#include <cstdint>    
#include <cstdlib>       
#include <cstring>
#include <cstdio>        
#include <cerrno>        
#include <unistd.h>      
#include <arpa/inet.h>   
#include <sys/socket.h>  
#include <netinet/ip.h>  
#include <iostream> 
#include <string>

static void msg(const std::string& msg){ 
    std::cerr << msg << '\n';  ;
}

static void die(const std::string& msg){
    int err = errno;
    std::cerr << "[" << err << "] " << msg << '\n';
    abort();
}


static int32_t read_all(int fd,std::string& buf, size_t n,size_t offset){
    if (buf.size() < offset + n){
         return -1;
        }
    
    size_t tot = 0;
    while (tot < n) {             
        ssize_t rv = read(fd, buf.data()+offset, n - tot);  // 关键：读剩余部分
        if (rv <= 0) return -1;
        tot += (size_t)rv;        // 仅增加偏移量
    }
    return 0;
}

static int32_t write_all(int fd,std::string& buf, size_t n){
    if (buf.size() <  n){
         return -1;
        }
    
    size_t tot = 0;
    while (tot < n) {             
        ssize_t rv = write(fd, buf.data(), n - tot);  // 读剩余部分
        if (rv <= 0) return -1;
        tot += (size_t)rv;        // 仅增加偏移量
    }
    return 0;
}

const size_t max_k_msg = 4096;

static int32_t query(int fd, const std::string& text){
    uint32_t len = (uint32_t)text.size();
    if (len > max_k_msg) {
        return -1;
    }

    std::string wbuf(4+max_k_msg,'\0');
    uint32_t len_n = htonl(len);
    memcpy(wbuf.data(), &len_n, 4);  // assume little endian
    memcpy(wbuf.data()+4, text.data(), len);
    if (int32_t err = write_all(fd, wbuf, 4 + len)) {
        return err;
    }
    // 4 bytes header
    std::string rbuf(4 + max_k_msg,'\0');
    errno = 0;
    int32_t err = read_all(fd, rbuf, 4,0);
    if (err) {
        msg(errno == 0 ? "EOF" : "read() error");
        return err;
    }

    uint32_t len_n_response;
    memcpy(&len_n_response, rbuf.data(), 4);
    len = ntohl(len_n_response);  // 转换为主机字节序
    
    if (len > max_k_msg) {
        msg("too long");
        return -1;
    }

    // reply body
    err = read_all(fd, rbuf, len,4);
    if (err) {
        msg("read() error");
        return err;
    }

    // do something
    std::cout<<"server says: "<<std::string_view(&rbuf[4], len)<<'\n';
    return 0;
}
int main(){
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd<0){
        die("socket()");
    }

    struct sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(1234);
    addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    int rv = connect(fd, (const struct sockaddr*) &addr, sizeof(addr));
    if (rv){
        die("connect");
    }

    // multiple requests
    int32_t err = query(fd, "hello1");
    if (err) {
        goto L_DONE;
    }
    err = query(fd, "hello2");
    if (err) {
        goto L_DONE;
    }
    err = query(fd, "hello3");
    if (err) {
        goto L_DONE;
    }

L_DONE:
    close(fd);
    return 0;
}