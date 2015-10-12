/*
* Copyright (C) 2013 STMicroelectronics SA
*
* Author: <yannick.fertre@st.com> for STMicroelectronics.
* Author: <hugues.fruchet@st.com> for STMicroelectronics.
*/

#ifndef __GST_V4L2ENC_BUFFER_POOL_H__
#define __GST_V4L2ENC_BUFFER_POOL_H__

#include <gst/gst.h>
#include "gst/allocators/gstdmabuf.h"

typedef struct _GstV4L2EncBufferPool GstV4L2EncBufferPool;
typedef struct _GstV4L2EncBufferPoolClass GstV4L2EncBufferPoolClass;
typedef struct _GstV4L2EncMeta GstV4L2EncMeta;

#include "gstv4l2enc.h"

G_BEGIN_DECLS
#define GST_TYPE_V4L2ENC_BUFFER_POOL      (gst_v4l2enc_buffer_pool_get_type())
#define GST_IS_V4L2ENC_BUFFER_POOL(obj)   (G_TYPE_CHECK_INSTANCE_TYPE ((obj), GST_TYPE_V4L2ENC_BUFFER_POOL))
#define GST_V4L2ENC_BUFFER_POOL(obj)      (G_TYPE_CHECK_INSTANCE_CAST ((obj), GST_TYPE_V4L2ENC_BUFFER_POOL, GstV4L2EncBufferPool))
#define GST_V4L2ENC_BUFFER_POOL_CAST(obj) ((GstV4L2EncBufferPool*)(obj))
    struct _GstV4L2EncBufferPool
{
  GstBufferPool parent;
  GstV4L2Enc *enc;
  GstAllocator *allocator;
  GstAllocationParams params;

  gint video_fd;
  guint num_buffers;            /* number of total buffers in pool */
  guint num_buffers_available;  /* number of buffers available (ie some are reserved for driver) */
  guint num_allocated;          /* number of buffers allocated by the driver */
};

struct _GstV4L2EncBufferPoolClass
{
  GstBufferPoolClass parent_class;
};

struct _GstV4L2EncMeta
{
  GstMeta meta;
  gpointer mem;
  struct v4l2_buffer vbuffer;
  struct v4l2_plane planes[2];
  gboolean v4l2_dequeued;       /* is this buffer v4l2-dequeued or not */
};

GType gst_v4l2enc_meta_api_get_type (void);
const GstMetaInfo *gst_v4l2enc_meta_get_info (void);
#define GST_V4L2ENC_META_GET(buf) ((GstV4L2EncMeta *)gst_buffer_get_meta(buf,gst_v4l2enc_meta_api_get_type()))
#define GST_V4L2ENC_META_ADD(buf) ((GstV4L2EncMeta *)gst_buffer_add_meta(buf,gst_v4l2enc_meta_get_info(),NULL))

GType gst_v4l2enc_buffer_pool_get_type (void);

GstBufferPool *gst_v4l2enc_buffer_pool_new (GstV4L2Enc * enc);
GstFlowReturn gst_v4l2enc_buffer_pool_process (GstBufferPool * bpool,
    GstBuffer * buf);

G_END_DECLS
#endif /*__GST_V4L2ENC_BUFFER_POOL_H__ */
