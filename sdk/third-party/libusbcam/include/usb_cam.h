#ifndef _USB_CAM_API_H_
#define _USB_CAM_API_H_


#ifdef _WIN32
#define DLL_API  __stdcall
#else
#define DLL_API
#endif


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif


/**
 * \ingroup usb_cam_error
 * Error codes. Most usb_cam functions return 0 on success or one of these
 * codes on failure.
 */
typedef enum {
    CAM_ERROR_FAILED = -1,        /** Unkown reason */
    CAM_ERROR_NULLPTR = -2,       /** Some parameter is NULL */
    CAM_ERROR_TIMEOUT = -3,       /** Operation timed out */
    CAM_ERROR_UNSUPPORT = -4,     /** Operation not supported */
    CAM_ERROR_INVALID_PARAM = -5, /** Invalid parameter */

    CAM_ERROR_IO_FILE = -10,      /** Failed in open/read/write file */

    CAM_ERROR_NO_CAMERA = -20,    /** Camera is not exist or connected */
    CAM_ERROR_NO_MEMORY = -21,    /** Insufficient memory */
} usb_cam_error_t;

typedef struct {
    void *priv;

    int (*connect)(void *priv, int sn);     /** be called when accepting the new camera */
    int (*disconnect)(void *priv, int sn);  /** be called when can't connect to the camera */
} usb_cam_netserver_t;


/**********************************************************************
 * APIs of library
 *********************************************************************/
/**
 * set debug level
 *
 * @param[in]   level  new debug level; 1:err; 2:wrn; 3:inf
 *
 * @return      old debug level
 */
int DLL_API usb_cam_set_debug_level(int level);


/**
 * get lib's version
 *
 * @param[in]   version  be used to store the library version
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_lib_ver(char *version);

/**
 * This function must be called at the beginning
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_func_init(void);


/**
 * This function must be called at the end of app
 * 
 * @return      always is zero(0)
 */
int DLL_API usb_cam_func_exit(void);


/**
 * setup and start the thread of netserver
 *
 * @param[in]   port  the listening port
 * @param[in]   conf  the callbacks of net server
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_netserver_init(short port, const usb_cam_netserver_t *conf);

int DLL_API usb_cam_netserver_exit(void);


/**
 * scan cameras on usb port, this API must be called before using other APIs
 *
 * @param[out]  sn_array  an array of size 64 to save devices' serial number
 *
 * @return      usb camera quantity
 */
int DLL_API usb_cam_scan_devices(int sn_array[]);



/**********************************************************************
 * API of camera devices
 *********************************************************************/
/**
 * get one cam dev's sn number
 *
 * @param[out]  sn  output serial number
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_cam_sn(int *sn);

/**
 * get camera model name
 *
 * @param[in]   sn     serial number
 * @param[out]  model  output model name
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_model(int sn, char *model);

/**
 * get camera firmware version
 *
 * @param[in]   sn       serial number
 * @param[out]  dev_ver  output firmware version
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_dev_ver(int sn, char *dev_ver);


/**
 * get camera ID string
 *
 * @param[in]   sn      serial number
 * @param[out]  id_str  output string, like PMA2625-220101001
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_id_str(int sn, char *id_str);


/**
 * get camera mshutter counter
 *
 * @param[in]   sn      serial number
 * @param[out]  count   output mshutter action counter
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_msh_cnt(int sn, int *count);


/**
 * set camera mshutter counter
 *
 * @param[in]   sn      serial number
 * @param[in]   msh_cnt new mshutter action counter
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_msh_cnt(int sn, int msh_cnt);


/**
 * set to format TF card
 *
 * @param[in]   sn      serial number
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_format_card(int sn);

/**
 * set camera shut down
 *
 * @param[in]   sn      serial number
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_shut_down(int sn);


/**
 * set camera reboot
 *
 * @param[in]   sn      serial number
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_reboot(int sn);



/**********************************************************************
 * APIs of images
 *********************************************************************/
/**
 * set to capture image
 *
 * @param[in]   sn      serial number
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_capture(int sn);


/**
 * get camera image ready status
 *
 * @param[in]   sn      serial number
 * @param[out]  img_rdy output ready status, 
 *                      if 1, the API usb_cam_get_img_file can be called.
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_img_ready(int sn, int *img_rdy);


/**
 * get camera total image quantity on tf card
 *
 * @param[in]   sn      serial number
 * @param[out]  img_cnt output image quantity
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_img_cnt(int sn, int *img_cnt);


/**
 * get camera free image quantity on tf card
 *
 * @param[in]   sn       serial number
 * @param[out]  free_cnt output free image quantity
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_free_pic_cnt(int sn, int *free_cnt);


/**
 * set to delete all photos
 *
 * @param[in]   sn       serial number
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_clean_img_all(int sn);


/**
 * set to delete a photo by index
 *
 * @param[in]   sn       serial number
 * @param[in]   idx      image index
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_clean_img(int sn, int idx);


/**
 * set to delate photos by start index and count
 *
 * @param[in]   sn       serial number
 * @param[in]   idx      start idx
 * @param[in]   cnt      image count
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_clean_img_idx_cnt(int sn, int idx, int cnt);


/**
 * get images folder info
 *
 * @param[in]   sn           serial number
 * @param[out]  count        output folder counter
 * @param[out]  img_dir_info photos quantity of each folder
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_img_dir_info(int sn, int *count, int img_dir_info[]);



/**********************************************************************
 * export functions of images in isp:
 *  1. get/set expo-param
 *  2. get/set wb-param
 *  3. get/set luma
 *  4. get va
 *  5. set zoom
 *********************************************************************/
/**
 * get camera exposure param
 *
 * @param[in]   sn           serial number
 * @param[out]  exp_speed    exposure shutter speed, eg:100 means time 1/100s
 * @param[out]  iso          iso sensivility, 50-3200
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_exposure_param(int sn, int *exp_speed, int *iso);


/**
 * set camera exposure param
 *
 * @param[in]   sn           serial number
 * @param[in]   exp_speed    exposure shutter speed, eg:100 means time 1/100s
 * @param[in]   iso          iso sensivility, 50-3200
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_exposure_param(int sn, int exp_speed, int iso);


/**
 * get camera exposure param
 *
 * @param[in]   sn           serial number
 * @param[out]  ae_mode      0:ae_auto, 1:ae_manual
 * @param[out]  exp_speed    exposure shutter speed, eg:100 means time 1/100s
 * @param[out]  iso          iso sensivility, 100-1600
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_expo_param(int sn, int *ae_mode,int *exp_speed, int *iso);


/**
 * set camera exposure param
 *
 * @param[in]   sn           serial number
 * @param[in]   ae_mode      0:ae_auto, 1:ae_manual
 * @param[in]   exp_speed    exposure shutter speed, eg:100 means time 1/100s
 * @param[in]   iso          iso sensivility, 100-1600
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_expo_param(int sn, int ae_mode, int exp_speed, int iso);


/**
 * get camera wb param
 *
 * @param[in]   sn           serial number
 * @param[out]  wb_mode      0:wb_auto,1:wb calibration,2:wb_manual,3:face wb
 * @param[out]  color_temp   wb manual set color temperature,1500-15000K
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_wb_param(int sn, int *wb_mode, int *color_temp);


/**
 * set camera wb param
 *
 * @param[in]   sn           serial number
 * @param[in]   wb_mode      0:wb_auto,1:wb calibration,2:wb_manual,3:face wb
 * @param[in]   color_temp   wb manual set color temperature,1500-15000K
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_wb_param(int sn, int wb_mode, int color_temp);


/**
 * get AE target luma
 *
 * @param[in]   sn           serial number
 * @param[out]  luma         get range [1,20]
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_ae_luma(int sn, int *luma);


/**
 * set AE target luma
 *
 * @param[in]   sn           serial number
 * @param[in]   luma         set range [1,20]
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_ae_luma(int sn, int luma);

/**
 * get camera image resolution
 *
 * @param[in]   sn           serial number
 * @param[out]  index		resolution index,eg:0:20M,1:8M
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_image_resolution(int sn, int *index);


/**
 * set camera image resolution
 *
 * @param[in]   sn           serial number
 * @param[in]   index	     resolution index,eg:0:20M,1:8M
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_image_resolution(int sn, int index);


/**********************************************************************
 * APIs of exporting photos which are stored in sd-card
 *********************************************************************/
/**
 * set camera prepare image for exporting
 *
 * @param[in]   sn           serial number
 * @param[in]   enable">1 is enable, 0 is disable</param>
 * @param[in]   idx1">start picture index</param>
 * @param[in]   idx2">end picture index</param>
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 *
 * eg: if export [1,100] picture of dev 1, call usb_cam_set_prepare_img(1,1,1,100);
 */
int DLL_API usb_cam_set_prepare_img(int sn, int enable, int idx1, int idx2);


/**
 * download an image to folder 
 *
 * @param[in]   sn           serial number
 * @param[in]   folder       input folder to save image
 * @param[out]  fname        output image file name
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_img_file(int sn, const char *folder, char *fname);


/**
 * get image data
 *
 * @param[in]   sn           serial number
 * @param[out]  buf          image data
 *
 * @return      On success, image size is returned; otherwise see usb_cam_error_t
 *
 * note: buf has some data before image, so you should call
 *       usb_cam_parse_img_header to get offset of image
 */
int DLL_API usb_cam_get_img_package(int sn, unsigned char *buf);


/**
 * type define of callback function of export photos
 *
 * @param[out]  out_sn       camera sn
 * @param[out]  out_index    photo index
 * @param[out]  out_fn       photo file name
 *
 * @return      if 1, stoping export; if 0, continue
 */
typedef int   (DLL_API *pf_export_proc_cb)(int out_sn,int out_index,char* out_fn);


/**
 * export TF card's photos from start index to end index
 *
 * @param[in]   sn           serial number
 * @param[in]   folder       input image save folder
 * @param[in]   start_idx    start image index
 * @param[in]   end_idx      end image index
 * @param[in]   pf_proc_cb   export process callback function
 * 
 * @return      image quantity exported
 */
int DLL_API usb_cam_export_photos(int sn, const char *folder,
        int start_idx, int end_idx, pf_export_proc_cb pf_proc_cb);



/**********************************************************************
 * APIs of getting real-time images
 *********************************************************************/
/**
 * set to link to host in case of capturing photo to PC 
 *
 * @param[in]   sn           serial number
 * @param[in]   link         0-unlink; 1-link
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_set_host_link(int sn, int link);


/**
 * get shot image 
 *
 * @param[in]   sn           serial number
 * @param[in]   folder       input image save folder
 * @param[out]  fname        output image name
 * @param[in]   time_ms      waiting time(if minus, wait forever)
 *
 * @return      On success, image size is returned; otherwise see usb_cam_error_t
 */
int DLL_API usb_cam_get_shot_img(int sn, const char *folder, char *fname, int time_ms);


/**
 * get shot image  to a special buff
 *
 * @param[in]   sn           serial number
 * @param[out]  buf          image data
 * @param[in]   time_ms      waiting time(if minus, wait forever)
 *
 * @return      On success, image size is returned; otherwise see usb_cam_error_t
 *
 * note: buf has some data before image, so you should call
 *       usb_cam_parse_img_header to get offset of image
 */
int DLL_API usb_cam_get_shot_img_to_buf(int sn, char *buf, int time_ms);



/**********************************************************************
 * APIs of upgrading
 *********************************************************************/
/**
 * compare camera firmware version to the upgrade.sw's version
 *
 * @param[in]   sn           serial number
 * @param[in]   folder       sw file folder, NULL=current folder
 * @param[in]   fname        sw file name
 *
 * @return      0-no upgrading;others-upgrading
 */
int DLL_API usb_cam_check_upgrade(int sn, const char *folder, const char *fname);


/**
 * upgrade camera's firmware
 *
 * @param[in]   sn           serial number
 * @param[in]   folder       sw file folder, NULL=current folder
 * @param[in]   fname        sw file name
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_system_upgrade(int sn, const char *folder, const char *fname);



/**********************************************************************
 * APIs of others functions
 *********************************************************************/
/**
 * decode image header
 *
 * @param[in]   buf          image data
 * @param[out]  head_size    header size
 * @param[out]  img_size     image's size
 * @param[out]  fn           the file name in sd card
 * @param[out]  sn           serial number
 *
 * @return      On success, image size is returned; otherwise see usb_cam_error_t
 */
int DLL_API usb_cam_parse_img_header(const unsigned char *buf, unsigned int *head_size,
        unsigned int *img_size, char *fn, unsigned int *sn);


/**
 * get one frame liveview image of BMP
 *
 * @param[in]   sn           serial number
 * @param[out]  buf          input a buffer(size larger than 3*960*480+54)
 *                           to save BMP data
 * @param[out]  size         output BMP size
 *
 * @return      On success, 0 is returned; otherwise @see usb_cam_error_t
 */
int DLL_API usb_cam_get_liveview_frame(int sn, unsigned char *buf, unsigned int *size);



#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif

