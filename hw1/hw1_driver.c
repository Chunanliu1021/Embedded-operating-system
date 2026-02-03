#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kdev_t.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/uaccess.h>  //copy_to/from_user()
#include <linux/gpio.h>     //GPIO
#include <linux/err.h>
//LED is connected to this GPIO
#define LED_1 (21)
#define LED_2 (20)
#define LED_3 (16)
#define LED_4 (12)
#define LED_5 (1)
#define LED_6 (7)
#define LED_7 (8)
#define LED_8 (25)

// 7 segment number LED
#define LED_a (2)
#define LED_b (3)
#define LED_c (4)
#define LED_d (17)
#define LED_e (27)
#define LED_f (22)
#define LED_g (10)

#define LED_DELAY_MS 1000
dev_t dev = 0;
static struct class *dev_class;
static struct cdev etx_cdev;
 
static int __init etx_driver_init(void);
static void __exit etx_driver_exit(void);
static void set_distance_led(int distance);
static void turn_off_all_leds(void);

static int distance_led = 0;
/*************** Driver functions **********************/
static int etx_open(struct inode *inode, struct file *file);
static int etx_release(struct inode *inode, struct file *file);
static ssize_t etx_write(struct file *filp, 
                const char *buf, size_t len, loff_t * off);
/******************************************************/
 
//File operation structure 
static struct file_operations fops =
{
  .owner          = THIS_MODULE,
  .write          = etx_write,
  .open           = etx_open,
  .release        = etx_release,
};

static int etx_open(struct inode *inode, struct file *file)
{
  pr_info("Device File Opened...!!!\n");
  return 0;
}


static int etx_release(struct inode *inode, struct file *file)
{
  pr_info("Device File Closed...!!!\n");
  return 0;
}


static void display_7_digit(int digit)
{
  switch (digit) {
  case 0:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 1);
    gpio_set_value(LED_f, 1);
    gpio_set_value(LED_g, 0);
    break;
  case 1:
    gpio_set_value(LED_a, 0);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 0);
    gpio_set_value(LED_e, 0);
    gpio_set_value(LED_f, 0);
    gpio_set_value(LED_g, 0);
    break;
  case 2:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 0);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 1);
    gpio_set_value(LED_f, 0);
    gpio_set_value(LED_g, 1);
    break;
  case 3:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 0);
    gpio_set_value(LED_f, 0);
    gpio_set_value(LED_g, 1);
    break;
  case 4:
    gpio_set_value(LED_a, 0);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 0);
    gpio_set_value(LED_e, 0);
    gpio_set_value(LED_f, 1);
    gpio_set_value(LED_g, 1);
    break;
  case 5:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 0);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 0);
    gpio_set_value(LED_f, 1);
    gpio_set_value(LED_g, 1);
    break;
  case 6:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 0);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 1);
    gpio_set_value(LED_f, 1);
    gpio_set_value(LED_g, 1);
    break;
  case 7:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 0);
    gpio_set_value(LED_e, 0);
    gpio_set_value(LED_f, 0);
    gpio_set_value(LED_g, 0);
    break;
  case 8:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 1);
    gpio_set_value(LED_f, 1);
    gpio_set_value(LED_g, 1);
    break;
  case 9:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 0);
    gpio_set_value(LED_f, 1);
    gpio_set_value(LED_g, 1);
    break;
  default:
    gpio_set_value(LED_a, 1);
    gpio_set_value(LED_b, 1);
    gpio_set_value(LED_c, 1);
    gpio_set_value(LED_d, 1);
    gpio_set_value(LED_e, 1);
    gpio_set_value(LED_f, 1);
    gpio_set_value(LED_g, 0);
    break;
  }
}

static void set_distance_led(int distance)
{
  switch (distance) {
    case 0:
      break;
    case 1:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 0);
      gpio_set_value(LED_3, 0);
      gpio_set_value(LED_4, 0);
      gpio_set_value(LED_5, 0);
      gpio_set_value(LED_6, 0);
      gpio_set_value(LED_7, 0);
      gpio_set_value(LED_8, 0);
      break;
    case 2:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 1);
      gpio_set_value(LED_3, 0);
      gpio_set_value(LED_4, 0);
      gpio_set_value(LED_5, 0);
      gpio_set_value(LED_6, 0);
      gpio_set_value(LED_7, 0);
      gpio_set_value(LED_8, 0);
      break;
    case 3:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 1);
      gpio_set_value(LED_3, 1);
      gpio_set_value(LED_4, 0);
      gpio_set_value(LED_5, 0);
      gpio_set_value(LED_6, 0);
      gpio_set_value(LED_7, 0);
      gpio_set_value(LED_8, 0);
      break;
    case 4:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 1);
      gpio_set_value(LED_3, 1);
      gpio_set_value(LED_4, 1);
      gpio_set_value(LED_5, 0);
      gpio_set_value(LED_6, 0);
      gpio_set_value(LED_7, 0);
      gpio_set_value(LED_8, 0);
      break;
    case 5:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 1);
      gpio_set_value(LED_3, 1);
      gpio_set_value(LED_4, 1);
      gpio_set_value(LED_5, 1);
      gpio_set_value(LED_6, 0);
      gpio_set_value(LED_7, 0);
      gpio_set_value(LED_8, 0);
      break;
    case 6:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 1);
      gpio_set_value(LED_3, 1);
      gpio_set_value(LED_4, 1);
      gpio_set_value(LED_5, 1);
      gpio_set_value(LED_6, 1);
      gpio_set_value(LED_7, 0);
      gpio_set_value(LED_8, 0);
        break;
    case 7:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 1);
      gpio_set_value(LED_3, 1);
      gpio_set_value(LED_4, 1);
      gpio_set_value(LED_5, 1);
      gpio_set_value(LED_6, 1);
      gpio_set_value(LED_7, 1);
      gpio_set_value(LED_8, 0);
        break;
    case 8:
      gpio_set_value(LED_1, 1);
      gpio_set_value(LED_2, 1);
      gpio_set_value(LED_3, 1);
      gpio_set_value(LED_4, 1);
      gpio_set_value(LED_5, 1);
      gpio_set_value(LED_6, 1);
      gpio_set_value(LED_7, 1);
      gpio_set_value(LED_8, 1);
        break;
    default:
      turn_off_all_leds();
      break;
  }
}

static void turn_off_all_leds(void)
{
  gpio_set_value(LED_1, 0);
  gpio_set_value(LED_2, 0);
  gpio_set_value(LED_3, 0);
  gpio_set_value(LED_4, 0);
  gpio_set_value(LED_5, 0);
  gpio_set_value(LED_6, 0);
  gpio_set_value(LED_7, 0);
  gpio_set_value(LED_8, 0);
}



static ssize_t etx_write(struct file *filp, const char __user *buf, size_t len, loff_t *off)
{
  uint16_t data[2];
  int price = 0;
  int reversed_price = 0;
  int dist_time;
  int digit;
  if (copy_from_user(data, buf, sizeof(data))) {
      return -EFAULT;
  }
  printk(KERN_INFO "Received distance: %u, price: %u\n", data[0], data[1]);

  distance_led = data[0];

  price = data[1];
  
  // Reverse the digits of the price
  while (price > 0) {
      int digit = price % 10;
      reversed_price = reversed_price * 10 + digit;
      price /= 10;
  }
  dist_time = distance_led * 2;
  
  for(int i = 0 ; i < dist_time ; i++){
    if(i%2 == 0){
      set_distance_led(distance_led);
      distance_led--;
    }
    digit = reversed_price % 10;
    reversed_price /= 10;
    display_7_digit(digit);
    msleep(500);
  }
  turn_off_all_leds();

  return sizeof(data);
}

static int __init etx_driver_init(void)
{
  /*Allocating Major number*/
  if((alloc_chrdev_region(&dev, 0, 1, "etx_Dev")) <0){
    pr_err("Cannot allocate major number\n");
    goto r_unreg;
  }
  pr_info("Major = %d Minor = %d \n",MAJOR(dev), MINOR(dev));
 
  /*Creating cdev structure*/
  cdev_init(&etx_cdev,&fops);
 
  /*Adding character device to the system*/
  if((cdev_add(&etx_cdev,dev,1)) < 0){
    pr_err("Cannot add the device to the system\n");
    goto r_del;
  }
 
  /*Creating struct class*/
  if(IS_ERR(dev_class = class_create(THIS_MODULE,"etx_class"))){
    pr_err("Cannot create the struct class\n");
    goto r_class;
  }
 
  /*Creating device*/
  if(IS_ERR(device_create(dev_class,NULL,dev,NULL,"etx_device"))){
    pr_err( "Cannot create the Device \n");
    goto r_device;
  }

 if(gpio_is_valid(LED_1) == false){
    pr_err("GPIO %d is not valid\n", LED_1);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_1,"LED_1") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_1);
    goto r_gpio;
  }
  gpio_direction_output(LED_1, 0);
  gpio_export(LED_1, false);

  if(gpio_is_valid(LED_2) == false){
    pr_err("GPIO %d is not valid\n", LED_2);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_2,"LED_2") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_2);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_2, 0);
  gpio_export(LED_2, false);

  if(gpio_is_valid(LED_3) == false){
    pr_err("GPIO %d is not valid\n", LED_3);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_3,"LED_3") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_3);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_3, 0);
  gpio_export(LED_3, false);

  if(gpio_is_valid(LED_4) == false){
    pr_err("GPIO %d is not valid\n", LED_4);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_4,"LED_4") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_4);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_4, 0);
  gpio_export(LED_4, false);

  if(gpio_is_valid(LED_5) == false){
    pr_err("GPIO %d is not valid\n", LED_5);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_5,"LED_5") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_5);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_5, 0);
  gpio_export(LED_5, false);

  if(gpio_is_valid(LED_6) == false){
    pr_err("GPIO %d is not valid\n", LED_6);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_6,"LED_6") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_6);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_6, 0);
  

  gpio_export(LED_6, false);

  if(gpio_is_valid(LED_7) == false){
    pr_err("GPIO %d is not valid\n", LED_7);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_7,"LED_7") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_7);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_7, 0);
  

  gpio_export(LED_7, false);

  if(gpio_is_valid(LED_8) == false){
    pr_err("GPIO %d is not valid\n", LED_8);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_8,"LED_8") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_8);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_8, 0);
  

  gpio_export(LED_8, false);
//***************************************************************//
  if(gpio_is_valid(LED_a) == false){
    pr_err("GPIO %d is not valid\n", LED_a);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_a,"LED_a") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_a);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_a, 0);
  

  gpio_export(LED_a, false);

  if(gpio_is_valid(LED_b) == false){
    pr_err("GPIO %d is not valid\n", LED_b);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_b,"LED_b") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_b);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_b, 0);
  

  gpio_export(LED_b, false);

  if(gpio_is_valid(LED_c) == false){
    pr_err("GPIO %d is not valid\n", LED_c);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_c,"LED_c") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_c);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_c, 0);
  

  gpio_export(LED_c, false);

  if(gpio_is_valid(LED_d) == false){
    pr_err("GPIO %d is not valid\n", LED_d);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_d,"LED_d") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_d);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_d, 0);
  

  gpio_export(LED_d, false);

  if(gpio_is_valid(LED_e) == false){
    pr_err("GPIO %d is not valid\n", LED_e);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_e,"LED_e") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_e);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_e, 0);
  

  gpio_export(LED_e, false);

  if(gpio_is_valid(LED_f) == false){
    pr_err("GPIO %d is not valid\n", LED_f);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_f,"LED_f") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_f);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_f, 0);
  

  gpio_export(LED_f, false);

  if(gpio_is_valid(LED_g) == false){
    pr_err("GPIO %d is not valid\n", LED_g);
    goto r_device;
  }
  
  //Requesting the GPIO
  if(gpio_request(LED_g,"LED_g") < 0){
    pr_err("ERROR: GPIO %d request\n", LED_g);
    goto r_gpio;
  }
  
  //configure the GPIO as output
  gpio_direction_output(LED_g, 0);
  

  gpio_export(LED_g, false);

//***************************************************************//
  pr_info("Device Driver Insert...Done!!!\n");
  return 0;
 
r_gpio:
  gpio_free(LED_1);
  gpio_free(LED_2);
  gpio_free(LED_3); 
  gpio_free(LED_4);
  gpio_free(LED_5);
  gpio_free(LED_6);
  gpio_free(LED_7); 
  gpio_free(LED_8);
  gpio_free(LED_a);
  gpio_free(LED_b);
  gpio_free(LED_c); 
  gpio_free(LED_d);
  gpio_free(LED_e);
  gpio_free(LED_f);
  gpio_free(LED_g); 

r_device:
  device_destroy(dev_class,dev);
r_class:
  class_destroy(dev_class);
r_del:
  cdev_del(&etx_cdev);
r_unreg:
  unregister_chrdev_region(dev,1);
  
  return -1;
}

/*
** Module exit function
*/ 
static void __exit etx_driver_exit(void)
{
  gpio_unexport(LED_1);
  gpio_free(LED_1);
  gpio_unexport(LED_2);
  gpio_free(LED_2);
  gpio_unexport(LED_3);
  gpio_free(LED_3);
  gpio_unexport(LED_4);
  gpio_free(LED_4);
  gpio_unexport(LED_5);
  gpio_free(LED_5);
  gpio_unexport(LED_6);
  gpio_free(LED_6);
  gpio_unexport(LED_7);
  gpio_free(LED_7);
  gpio_unexport(LED_8);
  gpio_free(LED_8);
  gpio_unexport(LED_a);
  gpio_free(LED_a);
  gpio_unexport(LED_b);
  gpio_free(LED_b);
  gpio_unexport(LED_c);
  gpio_free(LED_c);
  gpio_unexport(LED_d);
  gpio_free(LED_d);
  gpio_unexport(LED_e);
  gpio_free(LED_e);
  gpio_unexport(LED_f);
  gpio_free(LED_f);
  gpio_unexport(LED_g);
  gpio_free(LED_g);

  device_destroy(dev_class,dev);
  class_destroy(dev_class);
  cdev_del(&etx_cdev);
  unregister_chrdev_region(dev, 1);
  pr_info("Device Driver Remove...Done!!\n");
}
 
module_init(etx_driver_init);
module_exit(etx_driver_exit);
 
MODULE_LICENSE("GPL");
MODULE_VERSION("1.32");