#pragma once
#include "KoyoriNano.h"
#include <driver/i2s_std.h>

// Standard I2S, signed stereo 16-bit with the same sample on L and R.
class KoyoriNanoI2S : public KoyoriOutput {
  i2s_chan_handle_t tx=nullptr;
  bool enabled=false;
  static constexpr unsigned frames=128, blocks=4;
public:
  KoyoriNanoI2S()=default;
  KoyoriNanoI2S(const KoyoriNanoI2S&)=delete;
  KoyoriNanoI2S& operator=(const KoyoriNanoI2S&)=delete;
  ~KoyoriNanoI2S() { end(); }
  void end() {
    if (enabled) i2s_channel_disable(tx);
    if (tx) i2s_del_channel(tx);
    tx=nullptr; enabled=false;
  }
  bool begin(int bclk,int ws,int dout) {
    end();
    if (bclk<0 || ws<0 || dout<0 || bclk==ws || ws==dout || bclk==dout) return false;
    i2s_chan_config_t cfg=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO,I2S_ROLE_MASTER);
    cfg.dma_desc_num=blocks; cfg.dma_frame_num=frames; cfg.auto_clear=true;
    if (i2s_new_channel(&cfg,&tx,nullptr)!=ESP_OK) return false;
    i2s_std_config_t s={};
    s.clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(24000);
    s.slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT,I2S_SLOT_MODE_STEREO);
    s.gpio_cfg.mclk=I2S_GPIO_UNUSED;
    s.gpio_cfg.bclk=gpio_num_t(bclk);
    s.gpio_cfg.ws=gpio_num_t(ws);
    s.gpio_cfg.dout=gpio_num_t(dout);
    s.gpio_cfg.din=I2S_GPIO_UNUSED;
    if (i2s_channel_init_std_mode(tx,&s)!=ESP_OK || i2s_channel_enable(tx)!=ESP_OK) {
      end(); return false;
    }
    enabled=true;
    return true;
  }
  bool write(const int16_t* p,size_t n) override {
    if (!enabled || n>frames) return false;
    int16_t stereo[frames*2];
    for (size_t i=0;i<n;i++) stereo[2*i]=stereo[2*i+1]=p[i];
    size_t sent=0;
    return i2s_channel_write(tx,stereo,n*4,&sent,100)==ESP_OK && sent==n*4;
  }
  bool finish(const std::atomic<bool>& cancel) override {
    // Push a ring of silence through DMA, including the partial last block.
    static constexpr int16_t silence[frames]={};
    for (unsigned i=0;i<=blocks;i++) if (!write(silence,frames)) return false;
    return !cancel;
  }
};
