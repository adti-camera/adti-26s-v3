// C/C++
#include <set>
#include <map>
#include <mutex>
#include <thread>
#include <cstdio>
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



/**********************************************************************
 * inner class
 *********************************************************************/
#define LIVE_BMP_W      1920
#define LIVE_BMP_H      1080

struct CamerasInfo {
    int quit;
    std::mutex mutex;
    std::set<int> sn_array;
    std::map<int, std::thread *> background;
};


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

static int cameras_network_add(void *priv, int sn) {
    auto info = (CamerasInfo *)priv;

    std::lock_guard<std::mutex> auto_lock(info->mutex);
    info->sn_array.insert(sn);
    return 0;
}

static int cameras_network_del(void *priv, int sn) {
    auto info = (CamerasInfo *)priv;

    std::lock_guard<std::mutex> auto_lock(info->mutex);
    info->sn_array.erase(sn);
    return 0;
}

static int cameras_info_probe(struct CamerasInfo &info) {
    usb_cam_netserver_t conf;
    conf.priv = &info;
    conf.connect = cameras_network_add;
    conf.disconnect = cameras_network_del;

    usb_cam_netserver_init(6000, &conf);
	return 0;
}

static int cameras_info_exit(struct CamerasInfo &info) {
    for(auto &sn: info.sn_array) {
        usb_cam_set_prepare_img(sn, 0, 0, 0);
        usb_cam_set_host_link(sn, 0);
    }
    info.sn_array.clear();

    usb_cam_netserver_exit();
	return 0;
}



/**********************************************************************
 * static function - camera operations
 *********************************************************************/
static void cameras_take_photo(struct CamerasInfo &info) {
    for(auto &sn: info.sn_array) {
		auto ret = usb_cam_set_capture(sn);
        printf("cam[%d]: usb_cam_set_capture=%d", sn, ret);

		if(get_exit_sig() == 1) {
			break;
		}
	}
    milliseconds_sleep(100/* ms */);
}

static void cameras_set_exposure(struct CamerasInfo &info) {
	printf("please input the shutter speed and iso value,like 1200 800\n");
	int speed = 0, iso = 0;
	scanf("%d %d", &speed, &iso);

    for(auto &sn: info.sn_array) {
		auto ret = usb_cam_set_exposure_param(sn, speed, iso);
        printf("cam[%d]: usb_cam_set_exposure_param=%d\n", sn, ret);

        if(get_exit_sig() == 1) {
            break;
        }
	}

    milliseconds_sleep(100/* ms */);
}

static void cameras_get_img_cnt(struct CamerasInfo &info) {
    for(auto &sn: info.sn_array) {
		int cnt = 0;
		auto ret = usb_cam_get_img_cnt(sn, &cnt);
        if(ret == 0) {
            printf("cam[%d]: img_cnt=%d\n", sn, cnt);
        } else {
            printf("cam[%d]: usb_cam_get_img_cnt=%d\n", sn, ret);
        }

        if(get_exit_sig() == 1) {
            break;
        }
	}
}

static void save_img_buf_to_file(int sn, const char *buf, int size) {
	static int index = 0;
	char fname[32] = {'\0'};
	sprintf(fname, "CaptureIMG-%d\\%d.JPG", sn, index);

	FILE *file = fopen(fname, "wb");
	if(file != nullptr) {
		fwrite(buf, sizeof(char), size, file);
		fclose(file);
	}
	else {
		printf("open %s failed\n",fname);
	}

	index += 1;
}

static void cam_img_rcv_thread(int sn, std::string dir, int &quit) {
	/* max size: 32M(assume) */
	char *img_buf = new char[32 * 1024 * 1024];
	char *str = new char[dir.size() + 1];
	sprintf(str, "%s", dir.c_str());

	while(!quit) {
		auto ret = usb_cam_get_shot_img_to_buf(sn, img_buf, 2000);
		if (ret > 0) {
			unsigned int camsn = 0, head_size = 0, real_size = 0;
			usb_cam_parse_img_header((unsigned char *)img_buf,
					&head_size, &real_size, nullptr, &camsn);

			printf("cam[%d]: img_size=%d\n", sn, real_size);
			save_img_buf_to_file(sn, img_buf + head_size, real_size);
        } else if(ret != CAM_ERROR_TIMEOUT) {
			printf("cam[%d]: usb_cam_get_shot_img_to_buf=%d\n", sn, ret);
        }
		milliseconds_sleep(100/* ms */);
	}

	delete [] img_buf;
	delete [] str;
}

static void cameras_start_background(struct CamerasInfo &info) {
    if(info.quit == 0) {
        printf("cameras_start_background: already\n");
        return;
    }

    info.quit = 0;
    for(auto &sn: info.sn_array) {
		usb_cam_set_host_link(sn, 1);

		// try to create background dir
		std::string msg;
		std::string dir = std::string("CaptureIMG-") + std::to_string(sn);
        printf("cam[%d]: start capture to 'CaptureIMG-%d'\n", sn, sn);
		if(check_and_create_directory(dir, msg) < 0) {
			printf("cam[%d]: %s\n", sn, msg.c_str());
			continue;
		}

		// create a thread for receiving images
		if(info.background.find(sn) == info.background.end()) {
            auto background = new std::thread([&info, sn, dir] {
                    cam_img_rcv_thread(sn, dir, info.quit);
            });
            info.background.insert(std::make_pair(sn, background));
		}

        if(get_exit_sig() == 1) {
            break;
        }
	}
}

static void cameras_cancel_background(struct CamerasInfo &info) {
    info.quit = 1;
    for(auto &pair: info.background) {
        auto sn = pair.first;

        printf("cam[%d]: stop capture to 'CaptureIMG-%d'\n", sn, sn);
		usb_cam_set_host_link(sn, 0);

        pair.second->join();
        delete pair.second;
	}

    info.background.clear();
}

static void cameras_get_one_frame(struct CamerasInfo &info) {
	int size = 16 * 1024 * 1024; /* 16M */
	unsigned char *buffer = new unsigned char[size];
    if(buffer == nullptr) {
        printf("cameras_get_one_frame: malloc memory failed\n");
        return;
    }

    char fname[64] = {'\0'};
    unsigned int data_size = 0;
    for(auto &sn: info.sn_array) {
		auto ret = usb_cam_get_liveview_frame(sn, buffer, &data_size);
		if((ret >= 0) && (data_size > 0)) {
			sprintf(fname,"liveview-%d.bmp", sn);
            printf("cam[%d]: save liveview to '%s'", sn, fname);

			FILE *file = fopen(fname, "wb");
			if(file != nullptr) {
				fwrite(buffer, 1, data_size, file);
				fclose(file);
			}
		}
        if(get_exit_sig() == 1) {
            break;
        }
	}

	delete [] buffer;
}

static void cameras_upgrade_firmware(struct CamerasInfo &info) {
	// try to upgrade
    bool tips = false;
    char fname[FILENAME_MAX];
    for(auto &sn: info.sn_array) {
        printf("input cam[%d] firmware path: ", sn);
        scanf("%s", fname);

        auto ret = usb_cam_check_upgrade(sn, nullptr, fname);
        if(ret > 0) {
            // do upgrade
            printf("cam[%d]: upgrade from '%s'\n", sn, fname);
            usb_cam_system_upgrade(sn, nullptr, fname);
            tips = true;
            break;
        } else {
            printf("cam[%d: do not upgrade from '%s'\n", sn, fname);
        }

        if(get_exit_sig() == 1) {
            break;
        }
    }

	if(tips) {
		printf("Please exit this app and wait 3-5 minutes for camera reboot \n");
		set_exit_sig(1);
	}
}

static void cameras_shut_down(struct CamerasInfo &info) {
    for(auto &sn: info.sn_array) {
		usb_cam_set_shut_down(sn);
	}

    milliseconds_sleep(1000);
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
	{'l', "to save one frame liveview bmp image", cameras_get_one_frame},
	{'u', "to upgrade camera's firmware",         cameras_upgrade_firmware},
	{'s', "to shut down camera",                  cameras_shut_down},
};



/**********************************************************************
 * function: main
 *********************************************************************/
int main (int argc, char **argv) {
    printf("------------------------------------------------- \n");
    printf("network demo, copyright @ Seagull 2020-2023 \n");
    printf("------------------------------------------------- \n");

	// prepare usb camera
	struct CamerasInfo info;
	info.quit = 1;
	cameras_info_probe(info);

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
                std::lock_guard<std::mutex> auto_lock(info.mutex);
				item.handler(info);
				break;
			}
		}
		ch_input = next_char();
	}

    cameras_cancel_background(info);
	cameras_info_exit(info);
	return 0;
}
