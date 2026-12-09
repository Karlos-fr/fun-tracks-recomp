"""Native UV coverage checks, independent of global color-error averages."""
import numpy as np
from PIL import Image,ImageFilter


def native_rgb_at_hd(source, size):
    assert size[0] % source.width == size[1] % source.height == 0
    return np.asarray(source.convert('RGB').resize(size, Image.Resampling.NEAREST))


def coverage_stats(source, hd):
    native = native_rgb_at_hd(source, hd.size).max(axis=2)
    actual = np.asarray(hd.convert('RGB')).max(axis=2)
    source_max = np.asarray(source.convert('RGB')).max(axis=2)
    cell_max = np.asarray(hd.convert('RGB').resize(source.size, Image.Resampling.BOX)).max(axis=2)
    support=Image.fromarray((source_max>0).astype('uint8')*255)
    allowed=support.filter(ImageFilter.MaxFilter(3)).resize(hd.size,Image.Resampling.NEAREST)
    allowed_array=np.array(allowed)>0
    box=support.getbbox()
    if box:
        factor=hd.width/source.width;x0,y0,x1,y1=[round(v*factor) for v in box]
        bounds=np.zeros_like(allowed_array);bounds[y0:y1,x0:x1]=True;allowed_array&=bounds
    return dict(missing_used_hd_pixels=int(((native > 0) & (actual == 0)).sum()),
                missing_bright_hd_pixels=int(((native > 8) & (actual <= 8)).sum()),
                outside_native_zero_hd_pixels=int(((native == 0) & (actual > 0)).sum()),
                outside_native_tolerance_hd_pixels=int((~allowed_array & (actual>0)).sum()),
                useful_hd_pixels=int((native > 0).sum()),
                missing_used_native_texels=int(((source_max > 0) & (cell_max == 0)).sum()),
                missing_bright_native_texels=int(((source_max > 8) & (cell_max <= 8)).sum()))


def enforce_native_support(source, hd, strict_material=False):
    """Keep original voids, extend generated texels into unintended black holes.

    Only missing near-black texels are extrapolated, using nearby generated
    material with a matching source color. Existing painted detail stays intact.
    Original palette values 1..8 restore the almost-black native background,
    which must not be confused with an intentional RGB-zero UV void.
    """
    from scipy.spatial import cKDTree
    guide = native_rgb_at_hd(source, hd.size)
    original_max = guide.max(axis=2)
    rgb = np.array(hd.convert('RGB'), copy=True)
    before = coverage_stats(source, hd)
    if not strict_material and (original_max==0).any():
        # Reconstruct a smooth contour from the source mask instead of copying
        # 16-pixel stair steps into flags/lattice. Keep its exact bounding box;
        # an antialiased edge may enter only the immediately adjacent native cell.
        from scipy.ndimage import distance_transform_edt
        support=np.asarray(source).max(axis=2)>0
        signed=(distance_transform_edt(support)-distance_transform_edt(~support)).astype('float32')
        field=np.asarray(Image.fromarray(signed).resize(hd.size,Image.Resampling.BICUBIC))
        alpha=np.clip(field*(hd.width/source.width)+.5,0,1)
        support_image=Image.fromarray(support.astype('uint8')*255)
        allowed=np.asarray(support_image.filter(ImageFilter.MaxFilter(3)).resize(hd.size,Image.Resampling.NEAREST))>0
        box=support_image.getbbox();factor=hd.width/source.width
        x0,y0,x1,y1=[round(v*factor) for v in box]
        bounds=np.zeros_like(allowed);bounds[y0:y1,x0:x1]=True
        alpha*=allowed&bounds
        rgb=np.rint(rgb.astype('float32')*alpha[:,:,None]).astype('uint8')
    else:
        rgb[original_max == 0] = 0
    if strict_material:
        holes = (original_max > 8) & (rgb.max(axis=2) <= 8)
    else:
        # Pictograms and rock seams can contain legitimate fine black ink.
        # Repair absent native cells, not every dark HD detail inside a lit cell.
        small_max=np.asarray(Image.fromarray(rgb).resize(source.size,Image.Resampling.BOX)).max(axis=2)
        absent=(np.asarray(source).max(axis=2)>8)&(small_max<=8)
        absent_hd=np.asarray(Image.fromarray(absent.astype('uint8')*255).resize(hd.size,Image.Resampling.NEAREST))>0
        holes=absent_hd&(rgb.max(axis=2)<=8)
    count = int(holes.sum())
    if count and not strict_material:
        # A black check, window opening or printed stroke is legitimate dark
        # material, not a missing white feature. Preserve the generated art;
        # reserve RGB zero for the exterior instead of copying bright source
        # colors into differently placed fine details.
        rgb[holes]=np.maximum(rgb[holes],np.array([9,9,9],dtype='uint8'))
    elif count:
        # Spatially/color guided material extension, using generated texels only.
        # Subsample donors, not the delivered texture, to bound memory usage.
        donor = rgb[::2, ::2]
        yy, xx = np.where(donor.max(axis=2) > 8)
        assert len(xx), 'No generated material available for UV support repair'
        colors = donor[yy, xx]
        factor = hd.width / source.width
        features = np.column_stack((xx * 2 / factor * 3, yy * 2 / factor * 3, colors)).astype('float32')
        tree = cKDTree(features)
        qy, qx = np.where(holes)
        queries = np.column_stack((qx / factor * 3, qy / factor * 3, guide[qy, qx])).astype('float32')
        _, indices = tree.query(queries, workers=1)
        rgb[qy, qx] = colors[indices]
    floor = (original_max > 0) & (original_max <= 8) & (rgb.max(axis=2) == 0)
    rgb[floor] = guide[floor]
    image = Image.fromarray(rgb)
    after = coverage_stats(source, image)
    keys=['missing_used_native_texels','missing_bright_native_texels','outside_native_tolerance_hd_pixels']
    if strict_material:keys+=['missing_used_hd_pixels','missing_bright_hd_pixels','outside_native_zero_hd_pixels']
    assert not any(after[k] for k in keys), after
    return image, dict(before=before, after=after, extended_generated_texels=count if strict_material else 0,
                       dark_foreground_texels_neutralized=count if not strict_material else 0,
                       restored_near_black_native_background_texels=int(floor.sum()),strict_material=strict_material)
