// C/C++
#include <list>
#include <mutex>
#include <thread>
#include <cstdio>
#include <chrono>
#include <string>
#include <signal.h>

// os: win32 or linux
#ifndef _WIN32
#include <unistd.h>

#define milliseconds_sleep(args) usleep((args) * 1000)

#else
#include <io.h>
#define S_ISDIR(st_mode) ((st_mode & _S_IFDIR) == _S_IFDIR)

#include <direct.h>
#define mkdir(path, ...) _mkdir(path)

#include <windows.h>
#define milliseconds_sleep(args) Sleep(args)

#endif // _WIN32
#include <sys/stat.h>
#include <sys/types.h>

#include "usb_cam.h"



namespace {
/**********************************************************************
 * inner class
 *********************************************************************/
#define LIVE_BMP_W      1920
#define LIVE_BMP_H      1080

struct CamerasInfo {
	int dev_num;
	int sn_array[16];
	int exit_sig[16];
	std::thread *background[16];
};

#ifndef _WIN32
typedef struct
{
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} __attribute__((packed)) BITMAPFILEHEADER;

typedef struct
{
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} __attribute__((packed)) BITMAPINFOHEADER;
#endif


/**********************************************************************
 * static variables
 *********************************************************************/
static int __exit_sig = 0;



/**********************************************************************
 * static functions
 *********************************************************************/
static int get_exit_sig() {
	return __exit_sig;
}

static void set_exit_sig(int value) {
	__exit_sig = value;
}

static char next_char(void) {
	char ch_in = 0;
	if(get_exit_sig() == 1) {
		return 'q';
	}

	do {
		printf(">");
		scanf("%c",&ch_in);
		//printf("%#x,%d\n", ch_in, get_exit_sig());
		if (get_exit_sig() == 1) {
			return 'q';
		}
		if (ch_in != '\n' && ch_in != '\r') {
			getchar();
		}
	} while (ch_in == '\n' || ch_in == '\r');

	return ch_in;
}

char * get_time_func(int sn) {
	static char c_test_time[32] = "08.26-12.34.56.078.090";
	return c_test_time;
}

static int check_and_create_directory(std::string path, std::string &message) {
	int ret = access(path.c_str(), 0);
	if(ret == 0) {
		struct stat buf;
		ret = stat(path.c_str(), &buf);
		if(S_ISDIR(buf.st_mode)) {
			message = path + "is exist already";
		} else {
			message = path + "is exist, but isn't a dir";
			return -1;
		}
	} else {
		message = "mkdir " + path;
		if(mkdir(path.c_str(), 0777) == 0) {
			message += " successfully";
		} else {
			message += " failed";
			return -1;
		}
	}
	return 0;
}

static void sig_cb_app_exit(int param) {
	printf("press enter key to exit!\r\n");
	set_exit_sig(1);
}

static int init_cameras_info(struct CamerasInfo &info) {
	usb_cam_func_init();
	//usb_cam_set_debug_level(2);
	//usb_cam_register_time_fun(get_time_func);

	// check camera number
	info.dev_num = usb_cam_scan_devices(info.sn_array);
	printf("dev_num = %d\n", info.dev_num);
	if(info.dev_num == 0) {
		printf("Not find camera, please check camera!\n");
		return -1;
	}

	int img_cnt = 0;
	char version[64] = {0};
	for(int i = 0; i < info.dev_num; ++i) {
		usb_cam_get_dev_ver(info.sn_array[i], version);
		usb_cam_get_img_cnt(info.sn_array[i], &img_cnt);
		printf("sn-%d, %s, img_cnt = %d\n",
				info.sn_array[i], version, img_cnt);

		int speed = 0, iso = 0;
		usb_cam_get_exposure_param(info.sn_array[i], &speed, &iso);
		printf("shutter_speed = %d, iso_sensitivity = %d\n", speed, iso);
	}

	return 0;
}

static int destroy_cameras_info(struct CamerasInfo &info) {
	if(info.dev_num > 0) {
		for(int i = 0; i < info.dev_num; ++i) {
			usb_cam_set_prepare_img(info.sn_array[i], 0, 0, 0);
			usb_cam_set_host_link(info.sn_array[i], 0);
		}
	}

	usb_cam_func_exit();
	return 0;
}

static void cameras_take_photo(struct CamerasInfo &info) {
	printf("-- take photo \n");
	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		usb_cam_set_capture(info.sn_array[i]);
		milliseconds_sleep(100/* ms */);
		if(get_exit_sig() == 1) {
			return;
		}
	}
	printf("-- done \n");
}

static void cameras_set_exposure(struct CamerasInfo &info) {
	printf("-- please input the shutter speed and iso value,like 1200 800\n");
	int speed = 0, iso = 0;
	scanf("%d %d", &speed, &iso);

	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		auto ret = usb_cam_set_exposure_param(info.sn_array[i],speed,iso);
		milliseconds_sleep(100/* ms */);
		if (ret == 0) {
			printf("-- sn-%d setting OK\n", info.sn_array[i]);
		}
	}
}

static void cameras_get_img_cnt(struct CamerasInfo &info) {
	printf("-- get image cnt \n");
	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		int img_cnt = 0;
		usb_cam_get_img_cnt(info.sn_array[i],&img_cnt);
		printf("sn-%d, img_cnt = %d\n", info.sn_array[i], img_cnt);
	}
}

static void save_img_buf_to_file(int sn, const char *buf, int size) {
	static int index = 0;
	char fname[32] = {'\0'};
	sprintf(fname, "%d-%d.JPG", sn, index);

	FILE *file = fopen(fname, "wb");
	if(file != nullptr) {
		fwrite(buf, sizeof(char), size, file);
		fclose(file);
	}

	index += 1;
}

static void cam_img_rcv_thread(int sn, std::string dir, int &quit) {
	/* max size: 32M(assume) */
	char *img_buf = new char[0x2000000];
	char *str = new char[dir.size() + 1];
	sprintf(str, "%s", dir.c_str());

	while(!quit) {
#if 0
		char img_name[64] = {0};
		auto ret = usb_cam_get_shot_img(sn, str, img_name, 2000);
		if (ret > 0) {
			printf("get file %s\n",img_name);
		}
#else
		auto ret = usb_cam_get_shot_img_to_buf(sn, img_buf, 2000);
		if (ret > 0) {
			unsigned int sn = 0, head_size = 0, real_size = 0;
			usb_cam_parse_img_header((unsigned char *)img_buf,
					&head_size, &real_size, nullptr, &sn);

			/* TODO: do something */
			printf("sn-%d: capture img(size = %d)\n", sn, real_size);
			save_img_buf_to_file(sn, img_buf + head_size, real_size);
		}
#endif
		milliseconds_sleep(100/* ms */);
	}

	delete [] img_buf;
	delete [] str;
}

static void cameras_start_background(struct CamerasInfo &info) {
	printf("-- save photo to PC folder:\n");
	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		usb_cam_set_host_link(info.sn_array[i], 1);
		printf("CaptureIMG-%d\n", info.sn_array[i]);

		// try to create background dir
		std::string dir = "CaptureIMG-";
		dir += std::to_string(info.sn_array[i]);
		std::string message;
		if(check_and_create_directory(dir, message) < 0) {
			printf("%s\n", message.c_str());
			continue;
		}

		// create a thread for receiving images
		if(info.background[i] == nullptr) {
			info.exit_sig[i] = 0;
			info.background[i] = new std::thread(cam_img_rcv_thread,
					info.sn_array[i], dir, std::ref(info.exit_sig[i]));
		}
	}
	printf("-- done \n");
}

static void cameras_cancel_background(struct CamerasInfo &info) {
	printf("-- cancel photo saved to pc\n");
	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		usb_cam_set_host_link(info.sn_array[i], 0);

		if(info.background[i] != nullptr) {
			info.exit_sig[i] = 1;
			info.background[i]->join();

			delete info.background[i];
			info.background[i] = nullptr;
		}
	}
	printf("-- done \n");
}

static int ExportPhotosProcCB(int sn, int photo_idx, char* fname) {
	printf("cam %d export %d name %s\n", sn, photo_idx, fname);

	if(get_exit_sig() == 1) {
		return 1;
	}

	return 0;
}

static void cam_export_single_img(int sn, int start, int end) {
	/* max size: 32M(assume) */
	unsigned char *bytes = new unsigned char[0x2000000];
	usb_cam_set_prepare_img(sn, 1, start, end);
	for(auto i = start; i <= end; ++i) {
		int img_rdy = 0;
		for(int j = 0; (j < 20) && (img_rdy != 1); ++j) {
			usb_cam_get_img_ready(sn, &img_rdy);
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
		}
		if(img_rdy == 0) {
			printf("sn[%d]: export images[%d] failed\n", sn, i);
			continue;
		}
		auto img_size = usb_cam_get_img_package(sn, bytes);
		if(img_size >= 0) {
			char img_name[64] = {'\0'};
			unsigned int sn = 0, head_size = 0, real_size = 0;
			usb_cam_parse_img_header(bytes, &head_size, &real_size, img_name, &sn);

			// memory layout:
			// +---------------+---------------+
			// |   head data   |  image data   |
			// +---------------+---------------+
			// |<- head_size ->|<- real_size ->|
			printf("sn[%d]: recv img - %s[size = %d]\n", sn, img_name, real_size);
		}
	}
	usb_cam_set_prepare_img(sn, 0, 0, 0);
	delete [] bytes;
}

static void cameras_export_images(struct CamerasInfo &info) {
	printf("-- please input the range,like 1-10\n");
	int idx1 = 0, idx2 = 0;
	scanf("%d-%d", &idx1, &idx2);

	if((idx1 == 0) || (idx2 == 0) || (idx1 > idx2)) {
		return;
	}

	printf("-- begin export image %d ~ %d\n",idx1,idx2);
	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		int img_cnt = 0;
		char dcim_dir[64] = {'\0'};
		usb_cam_get_img_cnt(info.sn_array[i], &img_cnt);
		printf("->dev%d, img_cnt = %d\n", info.sn_array[i], img_cnt);

		if ((idx1 > img_cnt) || (idx2 > img_cnt)) {
			continue;
		}

		sprintf(dcim_dir, "ExportIMG-%d", info.sn_array[i]);

		std::string message;
		if(check_and_create_directory(dcim_dir, message) < 0) {
			printf("%s\n", message.c_str());
			continue;
		}

#if 0
		usb_cam_export_photos(info.sn_array[i],
				dcim_dir, idx1, idx2, ExportPhotosProcCB);
#else
		cam_export_single_img(info.sn_array[i], idx1, idx2);
#endif
	}
	printf("-- end export image \n");
}

static void cameras_get_one_frame(struct CamerasInfo &info) {
	printf("-- get one frame liveview bmp \n");

#ifndef _WIN32
	int buf_size = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER); // header
#else
	int buf_size = 54 * 2;
#endif	// _WIN32

	buf_size += LIVE_BMP_W * LIVE_BMP_H * 3;
	unsigned char *buf = (unsigned char *)malloc(buf_size);

	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		char fname[64] = {'\0'};
		unsigned int data_size = 0;
		usb_cam_get_liveview_frame(info.sn_array[i], buf, &data_size);
		if(data_size > 0) {
			sprintf(fname,"liveview-%d.bmp", info.sn_array[i]);
			FILE *file = fopen(fname, "wb");
			if(file != nullptr) {
				fwrite(buf, 1, data_size, file);
				fclose(file);
			}
		}
	}

	free(buf);
	printf("-- done \n");
}

static void cameras_delete_images(struct CamerasInfo &info) {
	printf("-- please input the range,like 1-10\n");

	int idx1 = 0, idx2 = 0;
	scanf("%d-%d",&idx1,&idx2);
	if((idx1 == 0) || (idx2 == 0) || (idx1 > idx2)) {
		return;
	}

	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		int img_cnt = 0;
		usb_cam_get_img_cnt(info.sn_array[i], &img_cnt);
		printf("->dev%d, img_cnt = %d\n", info.sn_array[i], img_cnt);

		if((idx1 > img_cnt) || (idx2 > img_cnt)) {
			continue;
		}

		int start_idx = idx1;
		int delete_cnt = idx2 - idx1 + 1;

		if(delete_cnt > 0) {
			printf("->clean dev%d image,waiting...\n", info.sn_array[i]);
			for(int k = idx1; k <= idx2; ++k) {
				usb_cam_set_clean_img(info.sn_array[i], start_idx);
			}
			printf("->done...\n");
		}
		milliseconds_sleep(1000);
	}
	printf("-- end clean image \n");
}

static void cameras_upgrade_firmware(struct CamerasInfo &info) {
	printf("-- begin upgrade firmware \n");
	int need_upgrade = 0;
	struct {
		int exits;
		char fname[32];
	} fws[2] = {
		{false, "upgrade_s26f25.sw",},
		{false, "upgrade_s26f35.sw",},
	};

	// check firmware is exits
	for(int i = 0; i < 2; ++i) {
		auto file = fopen(fws[i].fname, "rb");
		if(file != nullptr) {
			fws[i].exits = true;
			fclose(file);
		}
	}
	if((fws[0].exits == false) && (fws[1].exits == false)) {
		printf("Not find %s or %s in current folder!\n",
				fws[0].fname, fws[1].fname);
		return;
	}

	// try to upgrade
	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		for(int j = 0; j < 2; ++j) {
			if(fws[j].exits == false) {
				continue;
			}

			auto sn = info.sn_array[i];
			auto ret = usb_cam_check_upgrade(sn, nullptr, fws[j].fname);
			if(ret > 0) {// higher version
				printf("dev%d upgrade %s\n", sn, fws[j].fname);
				need_upgrade += 1;
				usb_cam_system_upgrade(sn, nullptr, fws[j].fname);
				break;
			} else {
				printf("dev%d not upgrade with %s\n", sn, fws[j].fname);
			}
		}
	}
	if(need_upgrade) {
		printf("Please exit this app and wait 3-5 minutes for camera reboot \n");
		set_exit_sig(1);
	}
	printf("-- end upgrade firmware \n");
}

static void cameras_shut_down(struct CamerasInfo &info) {
	printf("-- shut down camera \n");
	for(int i = 0; (i < info.dev_num) && (get_exit_sig() == 0); ++i) {
		usb_cam_set_shut_down(info.sn_array[i]);
		milliseconds_sleep(1000);
	}
	printf("-- done \n");

	set_exit_sig(1);
}



/**********************************************************************
 * static variables
 *********************************************************************/
static struct {
	char input;
	const char *usage;
	void (*handler)(struct CamerasInfo &info);
} __input_handler[] = {
	{'t', "to take photo",                        cameras_take_photo},
	{'a', "to set exposure param",                cameras_set_exposure},
	{'c', "to get image count",                   cameras_get_img_cnt},
	{'p', "to set photo saved to PC",             cameras_start_background},
	{'r', "to cancel photo saved to PC",          cameras_cancel_background},
	{'e', "to export image to PC",                cameras_export_images},
	{'l', "to save one frame liveview bmp image", cameras_get_one_frame},
	{'d', "to delete all image of camera",        cameras_delete_images},
	{'u', "to upgrade camera's firmware",         cameras_upgrade_firmware},
	{'s', "to shut down camera",                  cameras_shut_down},
};

}  // unamed namespace



/**********************************************************************
 * function: main
 *********************************************************************/
int main (int argc, char **argv) {
    printf("------------------------------------------------- \n");
    printf("demo code, copyright @ Seagull 2020-2023 \n");
    printf("------------------------------------------------- \n");

	// prepare usb camera
	struct CamerasInfo info = {0, {0}, {0}, {nullptr}};
	init_cameras_info(info);
	if(info.dev_num <= 0) {
		return 0;
	}

	// signal handle
	signal(SIGINT,sig_cb_app_exit);
    signal(SIGTERM,sig_cb_app_exit);

	// register input char and handler
	printf("Please input:\n");
	for(auto item: __input_handler) {
		printf("       '%c' %s\n", item.input, item.usage);
	}
	printf("       'q' to quit this demo\n");

	// input loop
	auto ch_input = next_char();
	while(ch_input != 'q') {
		printf("input: %c\n\n", ch_input);
		for(auto item: __input_handler) {
			if((ch_input == item.input) && (item.handler != nullptr)) {
				item.handler(info);
				break;
			}
		}
		ch_input = next_char();
	}

	destroy_cameras_info(info);
	printf("Byebye world!\n");
	return 0;
}
