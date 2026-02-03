#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h> // For kmalloc and kfree
#define MAJOR_NUM 236
#define DEVICE_NAME "my_dev"
#define MAX_BUFFER_SIZE 100


MODULE_LICENSE("GPL");
static char shared_buffer[MAX_BUFFER_SIZE]; 
static int buffer_size = 0;  

// Function to convert character to 16-segment format
static unsigned short convert_to_16_segment(char c) {
    static const unsigned short seg_for_c[27] = {
        0b1111001100010001, // A
        0b0000011100000101, // b
        0b1100111100000000, // C
        0b0000011001000101, // d
        0b1000011100000001, // E
        0b1000001100000001, // F
        0b1001111100010000, // G
        0b0011001100010001, // H
        0b1100110001000100, // I
        0b1100010001000100, // J
        0b0000000001101100, // K
        0b0000111100000000, // L
        0b0011001110100000, // M
        0b0011001110001000, // N
        0b1111111100000000, // O
        0b1000001101000001, // P
        0b0111000001010000, // q
        0b1100001100001001, // R
        0b1101110100010001, // S
        0b1100000001000100, // T
        0b0011111100000000, // U
        0b0000001100100010, // V
        0b0011001100001010, // W
        0b0000000010101010, // X
        0b0000000010100100, // Y
        0b1100110000100010, // Z
        0b0000000000000000  // Space
    };

    if (c >= 'A' && c <= 'Z') {
        return seg_for_c[c - 'A'];
    } else if (c == ' ') {
        return seg_for_c[26];  // Space
    } else {
        return 0;  // Non-alphabetic characters are considered as space
    }
}


static ssize_t my_read(struct file *fp, char *buf, size_t count, loff_t *fpos) {
    ssize_t bytes_to_copy;
    
   
    if (*fpos >= buffer_size) return 0;
    

    bytes_to_copy = min(count, buffer_size - *fpos);
    
    if (copy_to_user(buf, shared_buffer + *fpos, bytes_to_copy) != 0) {

        return -EFAULT;
    }
    

    switch (*buf) {
    case 'A':
        if (copy_to_user(buf, "1111001100010001", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'B':
        if (copy_to_user(buf, "0000011100000101", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'C':
        if (copy_to_user(buf, "1100111100000000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'D':
        if (copy_to_user(buf, "0000011001000101", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'E':
        if (copy_to_user(buf, "1000011100000001", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'F':
        if (copy_to_user(buf, "1000001100000001", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'G':
        if (copy_to_user(buf, "1001111100010000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'H':
        if (copy_to_user(buf, "0011001100010001", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'I':
        if (copy_to_user(buf, "1100110001000100", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'J':
        if (copy_to_user(buf, "1100010001000100", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'K':
        if (copy_to_user(buf, "0000000001101100", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'L':
        if (copy_to_user(buf, "0000111100000000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'M':
        if (copy_to_user(buf, "0011001110100000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'N':
        if (copy_to_user(buf, "0011001110001000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'O':
        if (copy_to_user(buf, "1111111100000000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'P':
        if (copy_to_user(buf, "1000001101000001", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'Q':
        if (copy_to_user(buf, "0111000001010000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'R':
        if (copy_to_user(buf, "1110001100011001", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'S':
        if (copy_to_user(buf, "1101110100010001", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'T':
        if (copy_to_user(buf, "1100000001000100", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'U':
        if (copy_to_user(buf, "0011111100000000", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'V':
        if (copy_to_user(buf, "0000001100100010", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'W':
        if (copy_to_user(buf, "0011001100001010", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'X':
        if (copy_to_user(buf, "0000000010101010", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'Y':
        if (copy_to_user(buf, "0000000010100100", 16) != 0) {
            return -EFAULT;
        }
        break;
    case 'Z':
        if (copy_to_user(buf, "1100110000100010", 16) != 0) {
            return -EFAULT;
        }
        break;
    default:
        break;
}
    pr_info("Received data in my_read: %.*s\n", (int)bytes_to_copy, buf);
    *fpos += bytes_to_copy;
    
    return bytes_to_copy; 
}

static ssize_t my_write(struct file *fp, const char *buf, size_t count, loff_t *fpos) {
    ssize_t bytes_to_copy;
    // pr_info("Hello!");
    if (*fpos >= MAX_BUFFER_SIZE) return -ENOSPC; 
    
    bytes_to_copy = min(count, MAX_BUFFER_SIZE - *fpos);
    
    if (copy_from_user(shared_buffer + *fpos, buf, bytes_to_copy) != 0) {
        return -EFAULT;
    }
    // pr_info("Received data in my_write: %.*s\n", (int)bytes_to_copy, buf);

    *fpos += bytes_to_copy;
    
    buffer_size = *fpos;
    
    return bytes_to_copy;
}

static int my_open(struct inode *inode, struct file *fp) {
    printk("Call open\n");
    return 0;
}

struct file_operations my_fops = {
    .read = my_read,
    .write = my_write,
    .open = my_open
};

static int my_init(void) {
    printk("Call init\n");

    if (register_chrdev(MAJOR_NUM, DEVICE_NAME, &my_fops) < 0) {
        printk("Can not get major %d\n", MAJOR_NUM);
        return -EBUSY;
    }

    printk("My device is started and the major is %d\n", MAJOR_NUM);
    return 0;
}

static void my_exit(void) {
    unregister_chrdev(MAJOR_NUM, DEVICE_NAME);
    printk("Call exit\n");
}

module_init(my_init);
module_exit(my_exit);
